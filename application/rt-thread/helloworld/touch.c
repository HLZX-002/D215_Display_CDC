//touch.c
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <rtthread.h>
#include <rtdef.h>
#include <rtdevice.h>
#include <rthw.h>
#include <aic_log.h>

/* Owned by the CDC composite template (cdc_acm_template*.c).  The exact
 * qualifiers are repeated here so the compiler cannot cache stale values. */
extern volatile uint8_t dtr_enable;
extern volatile bool ep_tx_busy_flag;

/* Declared explicitly (identical to common/usb_dc.h and the CDC template)
 * instead of adding a cherryusb include path to this module. */
uint8_t runtime_in_ep(void);
int usbd_ep_start_write(const uint8_t ep, const uint8_t *data, uint32_t data_len);

/* Published by usb_mode_set_runtime(): true only while the product is in the
 * CDC runtime mode, i.e. exactly when the panel driver is allowed to report
 * coordinates to the host. */
extern volatile bool touch_data_enabled;

#if defined(AIC_USB_OSD_TOUCH_ENABLE)
/* V1.64: the whole CDC touch-report path is compiled out for display-only
 * products built with CONFIG_AIC_USB_OSD_TOUCH_ENABLE=n.  The stubs below
 * keep the USB callbacks and the touch-panel driver linked unchanged; the
 * host simply never receives Touch[D]/Touch[U] reports. */

/* Same depth as the V1.62 14.5" build that reports touch correctly. */
#define TOUCH_QUEUE_SIZE   64
#define TOUCH_PACKET_SIZE  32

typedef struct {
    char data[TOUCH_PACKET_SIZE];
    uint16_t len;
    int8_t id;
    bool is_down;
    uint32_t timestamp;
} touch_event_t;

static struct {
    touch_event_t events[TOUCH_QUEUE_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} touch_queue;

/* USB DMA must keep the submitted buffer valid until the IN callback, so the
 * packet is copied out of the ring here instead of being sent in place. */
static touch_event_t touch_tx_event;
static volatile bool touch_tx_in_flight;
static volatile rt_tick_t touch_tx_start_tick;

/* A completion can be lost (host stops polling, endpoint aborted).  Without a
 * bound the in-flight flag stays set and reporting never resumes while the
 * panel keeps producing events. */
#define TOUCH_TX_TIMEOUT_MS 500

static bool touch_queue_coalesce_move(const touch_event_t *event)
{
    uint8_t offset;

    if (!event->is_down)
        return false;

    /* Keep only the newest pending coordinate for one continuous contact. */
    for (offset = 0; offset < touch_queue.count; offset++) {
        uint8_t index = (touch_queue.tail + TOUCH_QUEUE_SIZE - 1 - offset) %
                        TOUCH_QUEUE_SIZE;

        if (touch_queue.events[index].id != event->id)
            continue;
        if (!touch_queue.events[index].is_down)
            break;

        touch_queue.events[index] = *event;
        return true;
    }

    return false;
}

static int format_touch_data(char *buf, int buf_size, int8_t id,
                             int16_t x, int16_t y, bool is_down)
{
    return snprintf(buf, buf_size, "Touch[%s],%d,%d,%d\n",
                    is_down ? "D" : "U", id, x, y);
}

static void touch_try_send(void)
{
    rt_base_t level;
    bool start_write = false;
    int ret;

    level = rt_hw_interrupt_disable();

    /* Recover from a lost IN completion (host stopped polling, endpoint
     * aborted by a reset/DTR toggle).  in_flight is only ever set below by
     * this function, so clearing ep_tx_busy_flag here cannot disturb a
     * control response - a response never sets in_flight. */
    if (touch_tx_in_flight) {
        if (!ep_tx_busy_flag ||
            (rt_tick_t)(rt_tick_get() - touch_tx_start_tick) >
                rt_tick_from_millisecond(TOUCH_TX_TIMEOUT_MS)) {
            touch_tx_in_flight = false;
            ep_tx_busy_flag = false;
        }
    }

    /*
     * Transmit gate: CDC runtime mode OR an open host port.
     *
     * dtr_enable alone is not enough - USBD_EVENT_SUSPEND clears it, and a bus
     * suspend during idle CDC operation would then silence touch reporting
     * permanently even though the tool is still open.  touch_data_enabled is
     * the authoritative "we are in CDC mode and owe the host coordinates"
     * flag, published by usb_mode_set_runtime().  The in-flight timeout above
     * recovers the endpoint if a write lands while the bus is suspended.
     */
    if (!touch_tx_in_flight && !ep_tx_busy_flag &&
        (dtr_enable || touch_data_enabled) && touch_queue.count > 0) {
        touch_tx_event = touch_queue.events[touch_queue.head];
        touch_queue.head = (touch_queue.head + 1) % TOUCH_QUEUE_SIZE;
        touch_queue.count--;
        touch_tx_in_flight = true;
        touch_tx_start_tick = rt_tick_get();
        ep_tx_busy_flag = true;
        start_write = true;
    }

    rt_hw_interrupt_enable(level);

    if (!start_write)
        return;

    ret = usbd_ep_start_write(runtime_in_ep(),
                              (const uint8_t *)touch_tx_event.data,
                              touch_tx_event.len);
    if (ret != 0) {
        level = rt_hw_interrupt_disable();

        /* One queue slot is reserved while a transfer is in flight. */
        if (touch_tx_in_flight) {
            touch_queue.head = (touch_queue.head + TOUCH_QUEUE_SIZE - 1) %
                               TOUCH_QUEUE_SIZE;
            touch_queue.events[touch_queue.head] = touch_tx_event;
            touch_queue.count++;
            touch_tx_in_flight = false;
        }
        ep_tx_busy_flag = false;

        rt_hw_interrupt_enable(level);
    }
}

int touch_queue_init(void)
{
    rt_base_t level = rt_hw_interrupt_disable();

    memset(&touch_queue, 0, sizeof(touch_queue));
    memset(&touch_tx_event, 0, sizeof(touch_tx_event));
    touch_tx_in_flight = false;

    rt_hw_interrupt_enable(level);
    return RT_EOK;
}

/*
 * Drop everything queued.  Called when a CDC session starts so the host only
 * ever sees reports produced after it opened the port.
 */
void touch_queue_reset(void)
{
    rt_base_t level = rt_hw_interrupt_disable();

    touch_queue.head = 0;
    touch_queue.tail = 0;
    touch_queue.count = 0;

    rt_hw_interrupt_enable(level);
}

/* Called from the USB IN-complete interrupt.  It must not take a mutex: the
 * previous implementation did exactly that inside a critical section, which
 * is illegal in interrupt context and stalled the report path. */
void touch_send_complete_callback(void)
{
    rt_base_t level = rt_hw_interrupt_disable();

    /* Ignore completions belonging to other CDC traffic. */
    if (touch_tx_in_flight)
        touch_tx_in_flight = false;

    rt_hw_interrupt_enable(level);
}

void send_touch_data(int8_t id, int16_t x, int16_t y, bool is_down)
{
    touch_event_t event = { 0 };
    rt_base_t level;
    int len;

    /*
     * Always queue, never test dtr_enable here.  dtr_enable is cleared by the
     * USB SUSPEND/DISCONNECT handlers, so gating on it silently threw away
     * every report after the first bus suspend and touch never came back on
     * the USB wire even though the panel kept producing events.  The V1.62
     * reference build only checks dtr at transmit time (touch_try_send) and
     * that is what is restored here: reports wait in the ring and resume as
     * soon as the host re-opens the port.
     */
    len = format_touch_data(event.data, sizeof(event.data), id, x, y,
                            is_down);
    if (len <= 0 || len >= (int)sizeof(event.data))
        return;

    event.len = (uint16_t)len;
    event.id = id;
    event.is_down = is_down;
    event.timestamp = rt_tick_get();

    level = rt_hw_interrupt_disable();

    if (touch_queue_coalesce_move(&event)) {
        rt_hw_interrupt_enable(level);
        touch_try_send();
        return;
    }

    /* Keep one slot free so a failed in-flight transfer can be restored.
     * Same eviction rule as the V1.62 14.5" build: drop the oldest entry and
     * stay FIFO, so a queued DOWN always keeps its UP behind it. */
    if (touch_queue.count >=
        (touch_tx_in_flight ? TOUCH_QUEUE_SIZE - 1 : TOUCH_QUEUE_SIZE)) {
        touch_queue.head = (touch_queue.head + 1) % TOUCH_QUEUE_SIZE;
        touch_queue.count--;
    }

    touch_queue.events[touch_queue.tail] = event;
    touch_queue.tail = (touch_queue.tail + 1) % TOUCH_QUEUE_SIZE;
    touch_queue.count++;

    rt_hw_interrupt_enable(level);
    touch_try_send();
}

/* Called from usbd_cdc_acm_bulk_in() after every completed IN transfer. */
void touch_bulk(void)
{
    touch_try_send();
}

/* 初始化函数 */
int touch_system_init(void)
{
    int ret = touch_queue_init();

    if (ret != RT_EOK) {
        pr_err("Touch queue init failed\n");
        return ret;
    }

    pr_info("Touch system initialized\n");
    return RT_EOK;
}
INIT_DEVICE_EXPORT(touch_system_init);

#else /* !AIC_USB_OSD_TOUCH_ENABLE */

/* Report-only stubs: identical signatures, zero side effects. */
void touch_send_complete_callback(void)
{
}

void send_touch_data(int8_t id, int16_t x, int16_t y, bool is_down)
{
    (void)id;
    (void)x;
    (void)y;
    (void)is_down;
}

void touch_bulk(void)
{
}

void touch_queue_reset(void)
{
}

int touch_queue_init(void)
{
    return RT_EOK;
}

int touch_system_init(void)
{
    return RT_EOK;
}

#endif /* AIC_USB_OSD_TOUCH_ENABLE */

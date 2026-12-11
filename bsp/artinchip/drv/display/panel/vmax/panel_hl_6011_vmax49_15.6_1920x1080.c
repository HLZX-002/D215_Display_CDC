/*
 * Copyright (c) 2026, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Board        : HL6011
 * Screen model : VMAXC49
 * Size         : 15.6 inch
 * Resolution   : 1920 x 1080
 * Interface    : MIPI DSI -> eDP bridge
 * Panel IC     : DSI-to-eDP bridge init table
 *
 * Ported from the shared multi-screen driver:
 *   bsp/artinchip/drv/display/panel/panel_dsi_jd9365.c
 *   branch AIC_SCREEN_VMAXC49_15_6
 * Timing / DSI / GPIO values are the AIC_SCREEN_VMAXC49_15_6 defaults in Kconfig.display.
 *
 * This file is self-contained: it owns all timing, DSI link and GPIO
 * power-on parameters for this physical panel.  The registry symbol
 * dsi_jd9365 is kept so panel_com.c needs no change.  The screen SN
 * stays with VMAXC49 in screen_sn_config.h.
 */

#include "../panel_com.h"
#include "../panel_dsi.h"
#include <aic_hal.h>

/* ---- HL6011 board panel control pins ---- */
#define VMAXC49_RESET_PIN        "PE.15"
#define VMAXC49_ON_PIN           "PE.9"

/* ---- Fixed timing for VMAXC49 1920 x 1080 ---- */
#define VMAXC49_PIXELCLOCK  152840000
#define VMAXC49_HACTIVE     1920
#define VMAXC49_HFP         150
#define VMAXC49_HBP         168
#define VMAXC49_HSW         12
#define VMAXC49_VACTIVE     1080
#define VMAXC49_VFP         26
#define VMAXC49_VBP         24
#define VMAXC49_VSW         2

static struct gpio_desc reset_gpio, on_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&on_gpio, VMAXC49_ON_PIN);
    panel_get_gpio(&reset_gpio, VMAXC49_RESET_PIN);

    panel_gpio_set_value(&on_gpio, 0);
    aic_delay_ms(2);
    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(120);
    panel_gpio_set_value(&reset_gpio, 0);
    aic_delay_ms(20);
    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(120);
}

static int panel_enable(struct aic_panel *panel)
{
    int ret;

    panel_gpio_init(panel);

    panel_di_enable(panel, 0);
    panel_dsi_send_perpare(panel);

    panel_dsi_dcs_send_seq(panel, 0x11, 0x00);
    aic_delay_ms(150);
    panel_dsi_dcs_send_seq(panel, 0x29, 0x00);
    aic_delay_ms(20);

    ret = panel_dsi_dcs_exit_sleep_mode(panel);
    if (ret < 0) {
        printf("Failed to exit sleep mode: %d\n", ret);
        return ret;
    }
    aic_delay_ms(120);

    ret = panel_dsi_dcs_set_display_on(panel);
    if (ret < 0) {
        printf("Failed to set display on: %d\n", ret);
        return ret;
    }
    aic_delay_ms(20);

    panel_dsi_setup_realmode(panel);

    panel_de_timing_enable(panel, 0);
#if defined(AIC_LVGL_USB_OSD_DEMO) && \
    (defined(LV_USB_OSD_LOGO_TYPE_VIDEO) || \
     defined(LV_USB_OSD_LOGO_TYPE_IMAGE))
    /*
     * Both logo owners light the panel only after their content has been
     * committed to the framebuffer; turning the backlight on here would
     * flash white/garbage before the logo appears.
     */
    panel_backlight_disable(panel, 0);
#else
    panel_backlight_enable(panel, 0);
#endif
    return 0;
}

static struct aic_panel_funcs panel_funcs = {
    .disable = panel_default_disable,
    .unprepare = panel_default_unprepare,
    .prepare = panel_default_prepare,
    .enable = panel_enable,
    .register_callback = panel_register_callback,
};

static struct display_timing panel_timing = {
    .pixelclock = VMAXC49_PIXELCLOCK,
    .hactive = VMAXC49_HACTIVE,
    .hfront_porch = VMAXC49_HFP,
    .hback_porch = VMAXC49_HBP,
    .hsync_len = VMAXC49_HSW,

    .vactive = VMAXC49_VACTIVE,
    .vfront_porch = VMAXC49_VFP,
    .vback_porch = VMAXC49_VBP,
    .vsync_len = VMAXC49_VSW,
};

static struct panel_dsi panel_dsi = {
    .mode = DSI_MOD_VID_BURST | DSI_MOD_NO_EOT_PACKET,
    .format = DSI_FMT_RGB888,
    .lane_num = 4,
};

/* Keep the established registry symbol so upper-layer behavior is unchanged. */
struct aic_panel dsi_jd9365 = {
    .name = "panel-jd9365",
    .timings = &panel_timing,
    .funcs = &panel_funcs,
    .dsi = &panel_dsi,
    .connector_type = AIC_MIPI_COM,
};

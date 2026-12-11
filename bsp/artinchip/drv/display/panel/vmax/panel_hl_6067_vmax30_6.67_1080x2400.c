/*
 * Copyright (c) 2026, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Board        : HL6067
 * Screen model : VMAXC30
 * Size         : 6.67 inch
 * Resolution   : 1080 x 2400
 * Interface    : MIPI DSI
 * Panel IC     : WXN667K-compatible DSI init table
 *
 * NOTE: the init table below is still guarded by "#if WXN667K", exactly as in
 *       the legacy driver.  WXN667K is not defined in the current project, so
 *       the table is compiled out here too -- behavior is unchanged.  Define
 *       WXN667K if this panel needs the vendor init sequence.
 *
 * Ported from the shared multi-screen driver:
 *   bsp/artinchip/drv/display/panel/panel_dsi_jd9365.c
 *   branch AIC_SCREEN_VMAXC30_6_67
 * Timing / DSI / GPIO values are the AIC_SCREEN_VMAXC30_6_67 defaults in Kconfig.display.
 *
 * This file is self-contained: it owns all timing, DSI link and GPIO
 * power-on parameters for this physical panel.  The registry symbol
 * dsi_jd9365 is kept so panel_com.c needs no change.  The screen SN
 * stays with VMAXC30 in screen_sn_config.h.
 */

#include "../panel_com.h"
#include "../panel_dsi.h"
#include <aic_hal.h>

/* ---- HL6067 board panel control pins ---- */
#define VMAXC30_RESET_PIN        "PD.6"
#define VMAXC30_ON_PIN           "PE.15"
#define VMAXC30_AVDD_PIN         "PE.5"
#define VMAXC30_FD_PIN           "PE.19"
#define VMAXC30_DEMUX_EN_PIN     "NONE"
#define VMAXC30_VDDIO_ON_PIN     "PE.2"
#define VMAXC30_DVDD_ON_PIN      "PE.3"
#define VMAXC30_IOVCC_PIN        "NONE"

/* ---- Fixed timing for VMAXC30 1080 x 2400 ---- */
#define VMAXC30_PIXELCLOCK  178500000
#define VMAXC30_HACTIVE     1080
#define VMAXC30_HFP         118
#define VMAXC30_HBP         30
#define VMAXC30_HSW         8
#define VMAXC30_VACTIVE     2400
#define VMAXC30_VFP         20
#define VMAXC30_VBP         8
#define VMAXC30_VSW         6

static struct gpio_desc reset_gpio, on_gpio, avdd_gpio, fd_gpio,
                        vddio_on_gpio, dvdd_on_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&avdd_gpio, VMAXC30_AVDD_PIN);
    panel_get_gpio(&vddio_on_gpio, VMAXC30_VDDIO_ON_PIN);
    panel_get_gpio(&on_gpio, VMAXC30_ON_PIN);
    panel_get_gpio(&dvdd_on_gpio, VMAXC30_DVDD_ON_PIN);
    panel_get_gpio(&reset_gpio, VMAXC30_RESET_PIN);
    panel_get_gpio(&fd_gpio, VMAXC30_FD_PIN);

    panel_gpio_set_value(&vddio_on_gpio, 1);
    aic_delay_ms(2);
    panel_gpio_set_value(&dvdd_on_gpio, 1);
    aic_delay_ms(3);
    panel_gpio_set_value(&on_gpio, 0);
    aic_delay_ms(3);
    panel_gpio_set_value(&fd_gpio, 1);
    aic_delay_ms(5);
    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(120);
    panel_gpio_set_value(&reset_gpio, 0);
    aic_delay_ms(50);
    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(120);

    panel_gpio_set_value(&avdd_gpio, 1);
}

static int panel_enable(struct aic_panel *panel)
{
    int ret;

    panel_gpio_init(panel);

    panel_di_enable(panel, 0);
    panel_dsi_send_perpare(panel);

    #if WXN667K
    panel_dsi_dcs_send_seq(panel, 0xFE, 0x40);
    panel_dsi_dcs_send_seq(panel, 0xB6, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x23, 0x08);
    panel_dsi_dcs_send_seq(panel, 0x24, 0x14);
    panel_dsi_dcs_send_seq(panel, 0x47, 0x12);
    panel_dsi_dcs_send_seq(panel, 0x48, 0x27);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0x62);
    panel_dsi_dcs_send_seq(panel, 0x4E, 0xFC);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0x82);
    panel_dsi_dcs_send_seq(panel, 0x07, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0x78);
    panel_dsi_dcs_send_seq(panel, 0x8A, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0x26);
    panel_dsi_dcs_send_seq(panel, 0x43, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x65, 0x1B);
    panel_dsi_dcs_send_seq(panel, 0x18, 0x46);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0x72);
    panel_dsi_dcs_send_seq(panel, 0x42, 0x31);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0xD4);
    panel_dsi_dcs_send_seq(panel, 0x40, 0x03);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0xFD);
    panel_dsi_dcs_send_seq(panel, 0x80, 0x06);
    panel_dsi_dcs_send_seq(panel, 0x83, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0xA0);
    panel_dsi_dcs_send_seq(panel, 0x06, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x6E, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0xA1);
    panel_dsi_dcs_send_seq(panel, 0x74, 0x70);
    panel_dsi_dcs_send_seq(panel, 0xC3, 0x8B);
    panel_dsi_dcs_send_seq(panel, 0xC4, 0xFF);
    panel_dsi_dcs_send_seq(panel, 0xC5, 0x7F);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0x38);
    panel_dsi_dcs_send_seq(panel, 0x17, 0x0F);
    panel_dsi_dcs_send_seq(panel, 0x18, 0x0F);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0xA1);
    panel_dsi_dcs_send_seq(panel, 0xCD, 0x5B);
    panel_dsi_dcs_send_seq(panel, 0xCE, 0xBB);
    panel_dsi_dcs_send_seq(panel, 0xCA, 0x80);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0xD1);
    panel_dsi_dcs_send_seq(panel, 0xB4, 0x01);
    panel_dsi_dcs_send_seq(panel, 0xFE, 0x40);
    panel_dsi_dcs_send_seq(panel, 0xAE, 0x30);
    panel_dsi_dcs_send_seq(panel, 0xAF, 0x40);
    panel_dsi_dcs_send_seq(panel, 0xB0, 0x46);
    panel_dsi_dcs_send_seq(panel, 0xBD, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xfe, 0x40);
    panel_dsi_dcs_send_seq(panel, 0xbd, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xfe, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xfa, 0x07);
    panel_dsi_dcs_send_seq(panel, 0xc2, 0x08);//08
    panel_dsi_dcs_send_seq(panel, 0x35, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x51, 0x0d, 0xbb);
    #endif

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
    .pixelclock = VMAXC30_PIXELCLOCK,
    .hactive = VMAXC30_HACTIVE,
    .hfront_porch = VMAXC30_HFP,
    .hback_porch = VMAXC30_HBP,
    .hsync_len = VMAXC30_HSW,

    .vactive = VMAXC30_VACTIVE,
    .vfront_porch = VMAXC30_VFP,
    .vback_porch = VMAXC30_VBP,
    .vsync_len = VMAXC30_VSW,
};

static struct panel_dsi panel_dsi = {
    .mode = DSI_MOD_VID_EVENT,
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

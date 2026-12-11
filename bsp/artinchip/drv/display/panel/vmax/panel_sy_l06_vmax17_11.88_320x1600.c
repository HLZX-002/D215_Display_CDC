/*
 * Copyright (c) 2026, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Board        : SY_L06
 * Screen model : VMAX17
 * Size         : 11.88 inch
 * Resolution   : 320 x 1600
 * Interface    : MIPI DSI
 * Panel IC     : DSI init table
 *
 * Ported from the shared multi-screen driver:
 *   bsp/artinchip/drv/display/panel/panel_dsi_jd9365.c
 *   branch AIC_SCREEN_VMAX17_11_88
 * Timing / DSI / GPIO values are the AIC_SCREEN_VMAX17_11_88 defaults in Kconfig.display.
 *
 * This file is self-contained: it owns all timing, DSI link and GPIO
 * power-on parameters for this physical panel.  The registry symbol
 * dsi_jd9365 is kept so panel_com.c needs no change.  The screen SN
 * stays with VMAX17 in screen_sn_config.h.
 */

#include "../panel_com.h"
#include "../panel_dsi.h"
#include <aic_hal.h>

/* ---- SY_L06 board panel control pins ---- */
#define VMAX17_RESET_PIN        "PE.6"
#define VMAX17_ON_PIN           "PE.2"
#define VMAX17_IOVCC_PIN        "PE.1"

/* ---- Fixed timing for VMAX17 320 x 1600 ---- */
#define VMAX17_PIXELCLOCK  60000000
#define VMAX17_HACTIVE     320
#define VMAX17_HFP         120
#define VMAX17_HBP         120
#define VMAX17_HSW         30
#define VMAX17_VACTIVE     1600
#define VMAX17_VFP         16
#define VMAX17_VBP         12
#define VMAX17_VSW         3

static struct gpio_desc reset_gpio, on_gpio, iovcc_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&reset_gpio, VMAX17_RESET_PIN);
    panel_get_gpio(&on_gpio, VMAX17_ON_PIN);
    panel_get_gpio(&iovcc_gpio, VMAX17_IOVCC_PIN);

    panel_gpio_set_value(&on_gpio, 0);
    panel_gpio_set_value(&iovcc_gpio, 0);
    aic_delay_ms(2);
    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(100);
    panel_gpio_set_value(&reset_gpio, 0);
    aic_delay_ms(50);
    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(130);
}

static int panel_enable(struct aic_panel *panel)
{
    int ret;

    panel_gpio_init(panel);

    panel_di_enable(panel, 0);
    panel_dsi_send_perpare(panel);

    #if 1
    panel_dsi_dcs_send_seq(panel, 0xB9, 0xF1, 0x12, 0x87); /// Set EXTC
    panel_dsi_dcs_send_seq(panel, 0xB2, 0x72, 0x04, 0x78); /// Set RSO
    panel_dsi_dcs_send_seq(panel, 0xB3,
    0x10, 0x10, 0x28, 0x28, 0x03, 0xFF, 0x00, 0x00, 0x00, 0x00); /// SET RGB
    panel_dsi_dcs_send_seq(panel, 0xB4, 0x80); /// Set Panel inversion
    panel_dsi_dcs_send_seq(panel, 0xB5, 0x09, 0x09); /// Set POWER
    panel_dsi_dcs_send_seq(panel, 0xB6, 0x3E, 0x3E); /// Set VCOM
    panel_dsi_dcs_send_seq(panel, 0xB8, 0x26, 0x22, 0xF0, 0x13); /// Set ECP
    panel_dsi_dcs_send_seq(panel, 0xBA,
    0x33, 0x81, 0x05, 0xF9, 0x0E, 0x0E, 0x20, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x44, 0x25, 0x00, 0x91, 0x0A, 0x00,
    0x00, 0x01, 0x4F, 0x01, 0x00, 0x00, 0x37); /// Set DSI
    panel_dsi_dcs_send_seq(panel, 0xBC, 0x47); /// Set VDC
    panel_dsi_dcs_send_seq(panel, 0xBF, 0x02, 0x10, 0x00, 0x80, 0x04); /// Set PCR
    panel_dsi_dcs_send_seq(panel, 0xC0, 0x73, 0x73, 0x50, 0x50, 0x00, 0x00, 0x12, 0x73, 0x00); /// Set SCR
    panel_dsi_dcs_send_seq(panel, 0xC1,
    0x85, 0x80, 0x32, 0x32, 0x77, 0xF4, 0x77, 0x77, 0xCC, 0xCC,
    0xFF, 0xFF, 0x11, 0x11, 0x00, 0x00, 0x32); /// Set POWER
    panel_dsi_dcs_send_seq(panel, 0xC7,
    0x10, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0xED, 0xC5,
    0x00, 0xA5); /// Set DSI
    panel_dsi_dcs_send_seq(panel, 0xC8, 0x10, 0x40, 0x1E, 0x03); /// Set SCR
    panel_dsi_dcs_send_seq(panel, 0xCC, 0x0B); /// Set Panel
    panel_dsi_dcs_send_seq(panel, 0xE0,
    0x00, 0x06, 0x0C, 0x2C, 0x39, 0x3F, 0x41, 0x3C, 0x05, 0x0A,
    0x0E, 0x12, 0x14, 0x13, 0x14, 0x11, 0x19, 0x00, 0x06, 0x0C,
    0x2C, 0x39, 0x3F, 0x41, 0x3C, 0x05, 0x0A, 0x0E, 0x12, 0x14,
    0x13, 0x14, 0x11, 0x19); /// Set Gamma2.2
    panel_dsi_dcs_send_seq(panel, 0xE1, 0x11, 0x11, 0x91, 0x00, 0x00, 0x00, 0x00); /// Set
    panel_dsi_dcs_send_seq(panel, 0xE3,
    0x07, 0x07, 0x0B, 0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0x04, 0xC0, 0x10); /// Set EQ
    panel_dsi_dcs_send_seq(panel, 0xE9,
    0x08, 0x00, 0x02, 0x05, 0xDB, 0x80, 0x31, 0x12, 0x31, 0x23,
    0x4F, 0x03, 0x80, 0x31, 0x47, 0x08, 0x00, 0x00, 0x06, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x88, 0x88,
    0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x84,
    0x08, 0xAB, 0xF4, 0x56, 0x70, 0x12, 0x38, 0x88, 0x88, 0x88,
    0x00, 0x00, 0x00, 0x01, 0x00, 0x80, 0x31, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00); /// Set GIP
    panel_dsi_dcs_send_seq(panel, 0xEA,
    0x96, 0x12, 0x00, 0x00, 0x00, 0xB4, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88,
    0x88, 0x88, 0x88, 0xF4, 0x08, 0xAB, 0x83, 0x21, 0x07, 0x65,
    0x48, 0x88, 0x88, 0x88, 0x23, 0x10, 0x00, 0x00, 0xF2, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x07, 0x8B, 0x00, 0x00, 0x40, 0x80, 0x38, 0x40, 0x80, 0x38,
    0x00, 0x01, 0x0B); /// Set GIP
    panel_dsi_dcs_send_seq(panel, 0xEF, 0xFF, 0xFF, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x11); //Sleep Out
    aic_delay_ms(120);
    panel_dsi_dcs_send_seq(panel, 0x29); ///Display On
    aic_delay_ms(20);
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
    .pixelclock = VMAX17_PIXELCLOCK,
    .hactive = VMAX17_HACTIVE,
    .hfront_porch = VMAX17_HFP,
    .hback_porch = VMAX17_HBP,
    .hsync_len = VMAX17_HSW,

    .vactive = VMAX17_VACTIVE,
    .vfront_porch = VMAX17_VFP,
    .vback_porch = VMAX17_VBP,
    .vsync_len = VMAX17_VSW,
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

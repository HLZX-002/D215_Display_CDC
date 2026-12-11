/*
 * Copyright (c) 2026, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Board        : SY_L06
 * Screen model : VMAXC50
 * Size         : 6 inch
 * Resolution   : 720 x 1440
 * Interface    : MIPI DSI
 * Panel IC     : DSI init table
 *
 * Ported from the shared multi-screen driver:
 *   bsp/artinchip/drv/display/panel/panel_dsi_jd9365.c
 *   branch AIC_SCREEN_VMAXC50_6
 * Timing / DSI / GPIO values are the AIC_SCREEN_VMAXC50_6 defaults in Kconfig.display.
 *
 * This file is self-contained: it owns all timing, DSI link and GPIO
 * power-on parameters for this physical panel.  The registry symbol
 * dsi_jd9365 is kept so panel_com.c needs no change.  The screen SN
 * stays with VMAXC50 in screen_sn_config.h.
 */

#include "../panel_com.h"
#include "../panel_dsi.h"
#include <aic_hal.h>

/* ---- SY_L06 board panel control pins ---- */
#define VMAXC50_RESET_PIN        "PE.6"
#define VMAXC50_ON_PIN           "PE.2"
#define VMAXC50_IOVCC_PIN        "PE.1"

/* ---- Fixed timing for VMAXC50 720 x 1440 ---- */
#define VMAXC50_PIXELCLOCK  75000000
#define VMAXC50_HACTIVE     720
#define VMAXC50_HFP         50
#define VMAXC50_HBP         56
#define VMAXC50_HSW         20
#define VMAXC50_VACTIVE     1440
#define VMAXC50_VFP         16
#define VMAXC50_VBP         20
#define VMAXC50_VSW         4

static struct gpio_desc reset_gpio, on_gpio, iovcc_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&reset_gpio, VMAXC50_RESET_PIN);
    panel_get_gpio(&on_gpio, VMAXC50_ON_PIN);
    panel_get_gpio(&iovcc_gpio, VMAXC50_IOVCC_PIN);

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
    panel_dsi_dcs_send_seq(panel, 0xB9,
    0xF1, 0x12, 0x83);
    panel_dsi_dcs_send_seq(panel, 0xB1,
    0x00, 0x00, 0x00, 0xDA, 0x80);
    panel_dsi_dcs_send_seq(panel, 0xB2,
    0xF0, 0x02, 0x70);
    panel_dsi_dcs_send_seq(panel, 0xB3,
    0x10, 0x10, 0x28, 0x28, 0x03, 0xFF, 0x00, 0x00, 0x00, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xB4,
    0x80);
    panel_dsi_dcs_send_seq(panel, 0xB5,
    0x08, 0x08);
    panel_dsi_dcs_send_seq(panel, 0xB6,
    0x7D, 0x7D);
    panel_dsi_dcs_send_seq(panel, 0xB8,
    0x26, 0x22, 0xF0, 0x13);
    panel_dsi_dcs_send_seq(panel, 0xBA,
    0x31, 0x81, 0x05, 0xF9, 0x0E, 0x0E, 0x20, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x44, 0x25, 0x00, 0x90, 0x0A, 0x00,
    0x00, 0x01, 0x4F, 0x01, 0x00, 0x00, 0x37);
    panel_dsi_dcs_send_seq(panel, 0xBC,
    0x47);
    panel_dsi_dcs_send_seq(panel, 0xBF,
    0x02, 0x11, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xC0,
    0x73, 0x73, 0x50, 0x50, 0x00, 0x00, 0x12, 0x70, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xC1,
    0x25, 0x00, 0x32, 0x32, 0x77, 0xE4, 0xFF, 0xFF, 0xCC, 0xCC,
    0x77, 0x77);
    panel_dsi_dcs_send_seq(panel, 0xC6,
    0x82, 0x00, 0xBF, 0xFF, 0x00, 0xFF);
    panel_dsi_dcs_send_seq(panel, 0xC7,
    0xB8, 0x00, 0x0A, 0x10, 0x01, 0x09);
    panel_dsi_dcs_send_seq(panel, 0xC8,
    0x10, 0x40, 0x1E, 0x02);
    panel_dsi_dcs_send_seq(panel, 0xCC,
    0x07);//0B 是正 07是反
    panel_dsi_dcs_send_seq(panel, 0xE0,
    0x00, 0x0A, 0x0D, 0x26, 0x36, 0x3F, 0x42, 0x35, 0x08, 0x0B,
    0x0C, 0x13, 0x14, 0x13, 0x14, 0x11, 0x18, 0x00, 0x0A, 0x0D,
    0x26, 0x36, 0x3F, 0x42, 0x35, 0x08, 0x0B, 0x0C, 0x13, 0x14,
    0x13, 0x14, 0x11, 0x18);
    panel_dsi_dcs_send_seq(panel, 0xE3,
    0x07, 0x07, 0x0B, 0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0x80, 0xC0, 0x10);
    panel_dsi_dcs_send_seq(panel, 0xE9,
    0xC8, 0x10, 0x08, 0x00, 0x00, 0xA0, 0x51, 0x12, 0x31, 0x23,
    0x47, 0x86, 0xA0, 0x51, 0x47, 0x08, 0x00, 0x00, 0x60, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00, 0x88, 0x88,
    0x80, 0x2F, 0x88, 0x88, 0x88, 0x88, 0x8F, 0x46, 0x02, 0x88,
    0x88, 0x81, 0x3F, 0x88, 0x88, 0x88, 0x88, 0x8F, 0x57, 0x13,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xEA,
    0x00, 0x1A, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x8F, 0x88, 0x83, 0x18, 0x88, 0x88, 0x88, 0x88,
    0x8F, 0x31, 0x75, 0x8F, 0x88, 0x82, 0x08, 0x88, 0x88, 0x88,
    0x88, 0x8F, 0x20, 0x64, 0x23, 0x10, 0x00, 0x00, 0xE8, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00);
    panel_dsi_dcs_send_seq(panel, 0xEF,
    0xFF, 0xFF, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x11, 0x00);
    aic_delay_ms(250);
    panel_dsi_dcs_send_seq(panel, 0x29, 0x00);
    aic_delay_ms(50);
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
    .pixelclock = VMAXC50_PIXELCLOCK,
    .hactive = VMAXC50_HACTIVE,
    .hfront_porch = VMAXC50_HFP,
    .hback_porch = VMAXC50_HBP,
    .hsync_len = VMAXC50_HSW,

    .vactive = VMAXC50_VACTIVE,
    .vfront_porch = VMAXC50_VFP,
    .vback_porch = VMAXC50_VBP,
    .vsync_len = VMAXC50_VSW,
};

static struct panel_dsi panel_dsi = {
    .mode = DSI_MOD_VID_BURST | DSI_MOD_NO_EOT_PACKET,
    .format = DSI_FMT_RGB888,
    .lane_num = 2,
};

/* Keep the established registry symbol so upper-layer behavior is unchanged. */
struct aic_panel dsi_jd9365 = {
    .name = "panel-jd9365",
    .timings = &panel_timing,
    .funcs = &panel_funcs,
    .dsi = &panel_dsi,
    .connector_type = AIC_MIPI_COM,
};

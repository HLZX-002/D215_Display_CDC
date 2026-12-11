/*
 * Copyright (c) 2026, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Board        : SY_L06
 * Screen model : VMAXC16
 * Size         : 9.16 inch
 * Resolution   : 462 x 1920
 * Interface    : MIPI DSI
 * Panel IC     : GC9703C-compatible DSI init table
 *
 * Ported from the shared multi-screen driver:
 *   bsp/artinchip/drv/display/panel/panel_dsi_jd9365.c
 *   branch AIC_SCREEN_VMAXC16_9_16
 * Timing / DSI / GPIO values are the AIC_SCREEN_VMAXC16_9_16 defaults in Kconfig.display.
 *
 * This file is self-contained: it owns all timing, DSI link and GPIO
 * power-on parameters for this physical panel.  The registry symbol
 * dsi_jd9365 is kept so panel_com.c needs no change.  The screen SN
 * stays with VMAXC16 in screen_sn_config.h.
 */

#include "../panel_com.h"
#include "../panel_dsi.h"
#include <aic_hal.h>

/* ---- SY_L06 board panel control pins ---- */
#define VMAXC16_RESET_PIN        "PE.6"
#define VMAXC16_ON_PIN           "PE.2"
#define VMAXC16_IOVCC_PIN        "PE.1"

/* ---- Fixed timing for VMAXC16 462 x 1920 ---- */
#define VMAXC16_PIXELCLOCK  70000000
#define VMAXC16_HACTIVE     462
#define VMAXC16_HFP         60
#define VMAXC16_HBP         50
#define VMAXC16_HSW         20
#define VMAXC16_VACTIVE     1920
#define VMAXC16_VFP         16
#define VMAXC16_VBP         20
#define VMAXC16_VSW         4

static struct gpio_desc reset_gpio, on_gpio, iovcc_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&reset_gpio, VMAXC16_RESET_PIN);
    panel_get_gpio(&on_gpio, VMAXC16_ON_PIN);
    panel_get_gpio(&iovcc_gpio, VMAXC16_IOVCC_PIN);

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
    panel_dsi_dcs_send_seq(panel,0xB9
    ,0xF1 ,0x12 ,0x87 );
    panel_dsi_dcs_send_seq(panel,0xB2
    ,0xE0 ,0x05 ,0x78);
    panel_dsi_dcs_send_seq(panel,0xB3
    ,0x10 ,0x10 ,0x28 ,0x28 ,0x03 ,0xFF ,0x00 ,0x00 ,0x00 ,0x00 ); /// SET RGB
    panel_dsi_dcs_send_seq(panel,0xB4
    ,0x80 ); /// Set Panel Inversion
    panel_dsi_dcs_send_seq(panel,0xB5
    ,0x08 ,0x08 ); /// Set BGP
    panel_dsi_dcs_send_seq(panel,0xB6
    ,0x62 ,0x62 ); /// Set VCOM
    panel_dsi_dcs_send_seq(panel,0xB8
    ,0x26 ,0x22 ,0xF0 ,0x13 );
    panel_dsi_dcs_send_seq(panel,0xBA
    ,0x33 ,0x81 ,0x05 ,0xF9 ,0x0E ,0x0E ,0x20 ,0x00 ,0x00 ,0x00
    ,0x00 ,0x00 ,0x00 ,0x00 ,0x44 ,0x25 ,0x00 ,0x91 ,0x0A ,0x00
    ,0x00 ,0x01 ,0x4F ,0x01 ,0x00 ,0x00 ,0x37 ); /// Set DSI
    panel_dsi_dcs_send_seq(panel,0xBC
    ,0x47 ); /// Set VDC
    panel_dsi_dcs_send_seq(panel,0xBF
    ,0x02 ,0x10 ,0x00 ,0x80 ,0x04 ); ///Set PCR
    panel_dsi_dcs_send_seq(panel,0xC0
    ,0x73 ,0x73 ,0x50 ,0x50 ,0x00 ,0x00 ,0x12 ,0x73 ,0x00 ); /// Set SCR
    panel_dsi_dcs_send_seq(panel,0xC1
    ,0x25 ,0x00 ,0x32 ,0x32 ,0x77 ,0xE4 ,0x77 ,0x77 ,0xCC ,0xCC
    ,0xFF ,0xFF ,0x11 ,0x11 ,0x00 ,0x00 ,0x32 ); /// Set POWER VGH VGL????????
    panel_dsi_dcs_send_seq(panel,0xC7
    ,0x10 ,0x00 ,0x0A ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0xED,0xC7
    ,0x00 ,0xA5 ); //
    panel_dsi_dcs_send_seq(panel,0xC8
    ,0x10 ,0x40 ,0x1E ,0x03 ); //
    panel_dsi_dcs_send_seq(panel,0xCC
    ,0x07 ); /// Set Panel
    panel_dsi_dcs_send_seq(panel,0xE0
    ,0x00 ,0x0C ,0x10 ,0x30 ,0x34 ,0x3F ,0x45 ,0x3F ,0x06 ,0x0B
    ,0x0D ,0x11 ,0x13 ,0x11 ,0x13 ,0x13 ,0x19 ,0x00 ,0x0C ,0x10
    ,0x30 ,0x34 ,0x3F ,0x45 ,0x3F ,0x06 ,0x0B ,0x0D ,0x11 ,0x13
    ,0x11 ,0x13 ,0x13 ,0x19 ); /// Set Gamma2.2
    panel_dsi_dcs_send_seq(panel,0xE1
    ,0x11 ,0x11 ,0x91 ,0x00 ,0x00 ,0x00 ,0x00 );
    panel_dsi_dcs_send_seq(panel,0xE3
    ,0x07 ,0x07 ,0x0B ,0x0B ,0x0B ,0x0B ,0x00 ,0x00 ,0x00 ,0x00
    ,0xFF ,0x84 ,0xC0 ,0x10 ); /// Set EQ
    panel_dsi_dcs_send_seq(panel,0xE9
    ,0xC8 ,0x10 ,0x0A ,0x10 ,0x0E ,0x80 ,0x45 ,0x12 ,0x31 ,0x23
    ,0x4F ,0x86 ,0x80 ,0x45 ,0x47 ,0x08 ,0x00 ,0xC0 ,0x01 ,0x00
    ,0x00 ,0x00 ,0x00 ,0xC0 ,0x01 ,0x00 ,0x00 ,0x00 ,0x4A ,0xBF
    ,0x88 ,0x11 ,0x33 ,0x55 ,0x77 ,0x31 ,0x88 ,0x88 ,0x88 ,0x4A
    ,0xBF ,0x88 ,0x00 ,0x22 ,0x44 ,0x66 ,0x20 ,0x88 ,0x88 ,0x88
    ,0x00 ,0x00 ,0x00 ,0x01 ,0x00 ,0x80 ,0x38 ,0x00 ,0x00 ,0x00
    ,0x00 ,0x00 ,0x00 ); /// Set GIP
    panel_dsi_dcs_send_seq(panel,0xEA
    ,0x96 ,0x18 ,0x00 ,0x00 ,0x00 ,0xB4 ,0x01 ,0x0B ,0x41 ,0x01
    ,0x02 ,0x00 ,0x4A ,0xB8 ,0xF8 ,0x66 ,0x44 ,0x22 ,0x00 ,0x02
    ,0x88 ,0x88 ,0x88 ,0x4A ,0xB8 ,0xF8 ,0x77 ,0x55 ,0x33 ,0x11
    ,0x13 ,0x88 ,0x88 ,0x88 ,0x23 ,0x00 ,0x00 ,0x00 ,0xB8 ,0x00
    ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00
    ,0x07 ,0x8B ,0x00 ,0x00 ,0x40 ,0x80 ,0x81 ,0x40 ,0x80 ,0x81
    ,0x00 ); /// Set GIP2
    panel_dsi_dcs_send_seq(panel,0xEF
    ,0xFF ,0xFF ,0x01 );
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
    .pixelclock = VMAXC16_PIXELCLOCK,
    .hactive = VMAXC16_HACTIVE,
    .hfront_porch = VMAXC16_HFP,
    .hback_porch = VMAXC16_HBP,
    .hsync_len = VMAXC16_HSW,

    .vactive = VMAXC16_VACTIVE,
    .vfront_porch = VMAXC16_VFP,
    .vback_porch = VMAXC16_VBP,
    .vsync_len = VMAXC16_VSW,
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

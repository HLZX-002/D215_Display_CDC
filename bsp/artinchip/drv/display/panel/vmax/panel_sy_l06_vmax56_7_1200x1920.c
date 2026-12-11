/*
 * Copyright (c) 2026, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Board        : SY_L06
 * Screen model : VMAXC56
 * Size         : 7 inch
 * Resolution   : 1200 x 1920
 * Interface    : MIPI DSI
 * Panel IC     : DSI init table
 *
 * Ported from the shared multi-screen driver:
 *   bsp/artinchip/drv/display/panel/panel_dsi_jd9365.c
 *   branch AIC_SCREEN_VMAXC56_7
 * Timing / DSI / GPIO values are the AIC_SCREEN_VMAXC56_7 defaults in Kconfig.display.
 *
 * This file is self-contained: it owns all timing, DSI link and GPIO
 * power-on parameters for this physical panel.  The registry symbol
 * dsi_jd9365 is kept so panel_com.c needs no change.  The screen SN
 * stays with VMAXC56 in screen_sn_config.h.
 */

#include "../panel_com.h"
#include "../panel_dsi.h"
#include <aic_hal.h>

/* ---- SY_L06 board panel control pins ---- */
#define VMAXC56_RESET_PIN        "PE.6"
#define VMAXC56_ON_PIN           "PE.2"
#define VMAXC56_IOVCC_PIN        "PE.1"

/* ---- Fixed timing for VMAXC56 1200 x 1920 ---- */
#define VMAXC56_PIXELCLOCK  149000000
#define VMAXC56_HACTIVE     1200
#define VMAXC56_HFP         100
#define VMAXC56_HBP         32
#define VMAXC56_HSW         12
#define VMAXC56_VACTIVE     1920
#define VMAXC56_VFP         18
#define VMAXC56_VBP         20
#define VMAXC56_VSW         2

static struct gpio_desc reset_gpio, on_gpio, iovcc_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&reset_gpio, VMAXC56_RESET_PIN);
    panel_get_gpio(&on_gpio, VMAXC56_ON_PIN);
    panel_get_gpio(&iovcc_gpio, VMAXC56_IOVCC_PIN);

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

    panel_dsi_dcs_send_seq(panel,0xE0,0xAB,0xBA);
    panel_dsi_dcs_send_seq(panel,0xFF,0x01);
    panel_dsi_dcs_send_seq(panel,0x83,0x16);
    panel_dsi_dcs_send_seq(panel,0x90,0x81);
    panel_dsi_dcs_send_seq(panel,0xFF,0x02);
    panel_dsi_dcs_send_seq(panel,0x80,0xB5);//VCOM
    panel_dsi_dcs_send_seq(panel,0x81,0x80);
    panel_dsi_dcs_send_seq(panel,0x82,0x50);
    panel_dsi_dcs_send_seq(panel,0xA2,0xB0);
    panel_dsi_dcs_send_seq(panel,0xA3,0x49);
    panel_dsi_dcs_send_seq(panel,0xA4,0x6B);
    panel_dsi_dcs_send_seq(panel,0xA5,0x34);//VGPH
    panel_dsi_dcs_send_seq(panel,0xA6,0x22);
    panel_dsi_dcs_send_seq(panel,0xA7,0x34);
    panel_dsi_dcs_send_seq(panel,0xA8,0x22);
    panel_dsi_dcs_send_seq(panel,0xA9,0x51);
    panel_dsi_dcs_send_seq(panel,0xAA,0xD4);
    panel_dsi_dcs_send_seq(panel,0xAB,0xA6);//VGH
    panel_dsi_dcs_send_seq(panel,0xAC,0x05);
    panel_dsi_dcs_send_seq(panel,0xAD,0xAB);
    panel_dsi_dcs_send_seq(panel,0xAE,0x3B);
    panel_dsi_dcs_send_seq(panel,0xAF,0x1B);//VGL
    panel_dsi_dcs_send_seq(panel,0xB0,0x1E);
    panel_dsi_dcs_send_seq(panel,0xB1,0xAB);
    panel_dsi_dcs_send_seq(panel,0xB2,0xC1);
    panel_dsi_dcs_send_seq(panel,0xB3,0x22);
    panel_dsi_dcs_send_seq(panel,0xB4,0xFF);
    panel_dsi_dcs_send_seq(panel,0xB5,0xCC);
    panel_dsi_dcs_send_seq(panel,0xB6,0x23);
    panel_dsi_dcs_send_seq(panel,0xB7,0x01);
    panel_dsi_dcs_send_seq(panel,0xBF,0x00);
    panel_dsi_dcs_send_seq(panel,0xC0,0x0E);
    panel_dsi_dcs_send_seq(panel,0xC1,0x00);
    panel_dsi_dcs_send_seq(panel,0xC2,0xFF);
    panel_dsi_dcs_send_seq(panel,0xC3,0x08);
    panel_dsi_dcs_send_seq(panel,0xC5,0xFF);
    panel_dsi_dcs_send_seq(panel,0xC7,0x00);
    panel_dsi_dcs_send_seq(panel,0xC8,0x03);
    panel_dsi_dcs_send_seq(panel,0xC9,0x12);
    panel_dsi_dcs_send_seq(panel,0xCA,0x29);
    panel_dsi_dcs_send_seq(panel,0xCB,0x41);
    panel_dsi_dcs_send_seq(panel,0xCE,0x06);
    panel_dsi_dcs_send_seq(panel,0xD1,0x7F);//255
    panel_dsi_dcs_send_seq(panel,0xD2,0x6F);//252
    panel_dsi_dcs_send_seq(panel,0xD3,0x67);//248
    panel_dsi_dcs_send_seq(panel,0xD4,0x67);//
    panel_dsi_dcs_send_seq(panel,0xD5,0x67);//
    panel_dsi_dcs_send_seq(panel,0xD6,0x67);//
    panel_dsi_dcs_send_seq(panel,0xD7,0x63);//
    panel_dsi_dcs_send_seq(panel,0xD8,0x61);//
    panel_dsi_dcs_send_seq(panel,0xD9,0x5F);//
    panel_dsi_dcs_send_seq(panel,0xDA,0x59);//
    panel_dsi_dcs_send_seq(panel,0xDB,0x55);//
    panel_dsi_dcs_send_seq(panel,0xDC,0x53);//
    panel_dsi_dcs_send_seq(panel,0xDD,0x51);//
    panel_dsi_dcs_send_seq(panel,0xDE,0x49);//
    panel_dsi_dcs_send_seq(panel,0xDF,0x2D);//8
    panel_dsi_dcs_send_seq(panel,0xE0,0x1B);//4
    panel_dsi_dcs_send_seq(panel,0xE1,0x00);//0
    panel_dsi_dcs_send_seq(panel,0xE2,0x7F);//255
    panel_dsi_dcs_send_seq(panel,0xE3,0x6F);//252
    panel_dsi_dcs_send_seq(panel,0xE4,0x67);//248
    panel_dsi_dcs_send_seq(panel,0xE5,0x67);//
    panel_dsi_dcs_send_seq(panel,0xE6,0x67);//
    panel_dsi_dcs_send_seq(panel,0xE7,0x67);//
    panel_dsi_dcs_send_seq(panel,0xE8,0x63);//
    panel_dsi_dcs_send_seq(panel,0xE9,0x61);//
    panel_dsi_dcs_send_seq(panel,0xEA,0x5F);//
    panel_dsi_dcs_send_seq(panel,0xEB,0x59);//
    panel_dsi_dcs_send_seq(panel,0xEC,0x55);//
    panel_dsi_dcs_send_seq(panel,0xED,0x53);//
    panel_dsi_dcs_send_seq(panel,0xEE,0x51);//28
    panel_dsi_dcs_send_seq(panel,0xEF,0x49);//12
    panel_dsi_dcs_send_seq(panel,0xF0,0x2D);//8
    panel_dsi_dcs_send_seq(panel,0xF1,0x1B);//4
    panel_dsi_dcs_send_seq(panel,0xF2,0x00);//0
    panel_dsi_dcs_send_seq(panel,0xFF,0x03);
    panel_dsi_dcs_send_seq(panel,0x9D,0x00);
    panel_dsi_dcs_send_seq(panel,0xFF,0x04);
    panel_dsi_dcs_send_seq(panel,0x80,0xFD);
    panel_dsi_dcs_send_seq(panel,0x81,0xCB);
    panel_dsi_dcs_send_seq(panel,0x82,0xA9);
    panel_dsi_dcs_send_seq(panel,0x83,0x80);
    panel_dsi_dcs_send_seq(panel,0x84,0x86);
    panel_dsi_dcs_send_seq(panel,0x85,0x66);
    panel_dsi_dcs_send_seq(panel,0x86,0x66);
    panel_dsi_dcs_send_seq(panel,0x87,0x60);
    panel_dsi_dcs_send_seq(panel,0x88,0xA0);
    panel_dsi_dcs_send_seq(panel,0x89,0x08);
    panel_dsi_dcs_send_seq(panel,0x8A,0xA0);
    panel_dsi_dcs_send_seq(panel,0x8B,0x08);
    panel_dsi_dcs_send_seq(panel,0x8C,0x02);
    panel_dsi_dcs_send_seq(panel,0x8D,0x80);
    panel_dsi_dcs_send_seq(panel,0x8E,0x00);
    panel_dsi_dcs_send_seq(panel,0x8F,0x00);
    panel_dsi_dcs_send_seq(panel,0x90,0x00);
    panel_dsi_dcs_send_seq(panel,0x91,0x05);
    panel_dsi_dcs_send_seq(panel,0x92,0x00);
    panel_dsi_dcs_send_seq(panel,0x93,0x0F);
    panel_dsi_dcs_send_seq(panel,0x94,0x00);
    panel_dsi_dcs_send_seq(panel,0x95,0x08);
    panel_dsi_dcs_send_seq(panel,0x96,0x00);
    panel_dsi_dcs_send_seq(panel,0x97,0x00);
    panel_dsi_dcs_send_seq(panel,0x98,0x00);
    panel_dsi_dcs_send_seq(panel,0x99,0x00);
    panel_dsi_dcs_send_seq(panel,0x9A,0x00);
    panel_dsi_dcs_send_seq(panel,0x9B,0x01);
    panel_dsi_dcs_send_seq(panel,0x9C,0x00);
    panel_dsi_dcs_send_seq(panel,0x9D,0x74);
    panel_dsi_dcs_send_seq(panel,0x9E,0x12);
    panel_dsi_dcs_send_seq(panel,0x9F,0xB2);
    panel_dsi_dcs_send_seq(panel,0xA0,0x07);
    panel_dsi_dcs_send_seq(panel,0xA1,0xA0);
    panel_dsi_dcs_send_seq(panel,0xA2,0x08);
    panel_dsi_dcs_send_seq(panel,0xA3,0x60);
    panel_dsi_dcs_send_seq(panel,0xA4,0x08);
    panel_dsi_dcs_send_seq(panel,0xA5,0x02);
    panel_dsi_dcs_send_seq(panel,0xA6,0x54);
    panel_dsi_dcs_send_seq(panel,0xA7,0x80);
    panel_dsi_dcs_send_seq(panel,0xA8,0x00);
    panel_dsi_dcs_send_seq(panel,0xA9,0x00);
    panel_dsi_dcs_send_seq(panel,0xAA,0x00);
    panel_dsi_dcs_send_seq(panel,0xAB,0x00);
    panel_dsi_dcs_send_seq(panel,0xAC,0x00);
    panel_dsi_dcs_send_seq(panel,0xAD,0x00);
    panel_dsi_dcs_send_seq(panel,0xAE,0x00);
    panel_dsi_dcs_send_seq(panel,0xAF,0x00);
    panel_dsi_dcs_send_seq(panel,0xB0,0x00);
    panel_dsi_dcs_send_seq(panel,0xB1,0x00);
    panel_dsi_dcs_send_seq(panel,0xB2,0x00);
    panel_dsi_dcs_send_seq(panel,0xB3,0x00);
    panel_dsi_dcs_send_seq(panel,0xB4,0x09);
    panel_dsi_dcs_send_seq(panel,0xB5,0x01);
    panel_dsi_dcs_send_seq(panel,0xB6,0x13);
    panel_dsi_dcs_send_seq(panel,0xB7,0x08);
    panel_dsi_dcs_send_seq(panel,0xB8,0x12);
    panel_dsi_dcs_send_seq(panel,0xB9,0x00);
    panel_dsi_dcs_send_seq(panel,0xBA,0x03);
    panel_dsi_dcs_send_seq(panel,0xBB,0x00);
    panel_dsi_dcs_send_seq(panel,0xBC,0x00);
    panel_dsi_dcs_send_seq(panel,0xBD,0x01);
    panel_dsi_dcs_send_seq(panel,0xBE,0x70);
    panel_dsi_dcs_send_seq(panel,0xBF,0xBA);
    panel_dsi_dcs_send_seq(panel,0xC0,0x98);
    panel_dsi_dcs_send_seq(panel,0xC1,0x76);
    panel_dsi_dcs_send_seq(panel,0xC2,0x54);
    panel_dsi_dcs_send_seq(panel,0xC3,0x32);
    panel_dsi_dcs_send_seq(panel,0xC4,0x10);
    panel_dsi_dcs_send_seq(panel,0xC5,0xCD);
    panel_dsi_dcs_send_seq(panel,0xC6,0xEF);
    panel_dsi_dcs_send_seq(panel,0xC7,0x00);
    panel_dsi_dcs_send_seq(panel,0xC8,0x00);
    panel_dsi_dcs_send_seq(panel,0xC9,0x20);
    panel_dsi_dcs_send_seq(panel,0xCB,0x21);
    panel_dsi_dcs_send_seq(panel,0xCD,0x27);
    panel_dsi_dcs_send_seq(panel,0xCF,0x10);
    panel_dsi_dcs_send_seq(panel,0xD0,0x12);
    panel_dsi_dcs_send_seq(panel,0xD1,0x14);
    panel_dsi_dcs_send_seq(panel,0xD2,0x16);
    panel_dsi_dcs_send_seq(panel,0xD3,0x18);
    panel_dsi_dcs_send_seq(panel,0xD4,0x1A);
    panel_dsi_dcs_send_seq(panel,0xD5,0x05);
    panel_dsi_dcs_send_seq(panel,0xD6,0x07);
    panel_dsi_dcs_send_seq(panel,0xD7,0x09);
    panel_dsi_dcs_send_seq(panel,0xD9,0x00);
    panel_dsi_dcs_send_seq(panel,0xDA,0x00);
    panel_dsi_dcs_send_seq(panel,0xDB,0x00);
    panel_dsi_dcs_send_seq(panel,0xDC,0x00);
    panel_dsi_dcs_send_seq(panel,0xDD,0x20);
    panel_dsi_dcs_send_seq(panel,0xDF,0x21);
    panel_dsi_dcs_send_seq(panel,0xE3,0x27);
    panel_dsi_dcs_send_seq(panel,0xE5,0x11);
    panel_dsi_dcs_send_seq(panel,0xE6,0x13);
    panel_dsi_dcs_send_seq(panel,0xE7,0x15);
    panel_dsi_dcs_send_seq(panel,0xE8,0x17);
    panel_dsi_dcs_send_seq(panel,0xE9,0x19);
    panel_dsi_dcs_send_seq(panel,0xEA,0x1B);
    panel_dsi_dcs_send_seq(panel,0xEB,0x06);
    panel_dsi_dcs_send_seq(panel,0xEC,0x08);
    panel_dsi_dcs_send_seq(panel,0xED,0x0A);
    panel_dsi_dcs_send_seq(panel,0xEF,0x00);
    panel_dsi_dcs_send_seq(panel,0xF0,0x00);
    panel_dsi_dcs_send_seq(panel,0xF1,0xA2);
    panel_dsi_dcs_send_seq(panel,0xF2,0x18);
    panel_dsi_dcs_send_seq(panel,0xF3,0x11);
    panel_dsi_dcs_send_seq(panel,0xF4,0x00);
    panel_dsi_dcs_send_seq(panel,0xF5,0x11);
    panel_dsi_dcs_send_seq(panel,0xF6,0x00);
    panel_dsi_dcs_send_seq(panel,0xF7,0x11);
    panel_dsi_dcs_send_seq(panel,0xF8,0x00);
    panel_dsi_dcs_send_seq(panel,0xF9,0x00);
    panel_dsi_dcs_send_seq(panel,0xFA,0x00);
    panel_dsi_dcs_send_seq(panel,0xFB,0x00);
    panel_dsi_dcs_send_seq(panel,0xFC,0x20);
    panel_dsi_dcs_send_seq(panel,0xFD,0x00);
    panel_dsi_dcs_send_seq(panel,0xFE,0x00);
    panel_dsi_dcs_send_seq(panel,0xFF,0x05);
    panel_dsi_dcs_send_seq(panel,0x8F,0xE8);
    panel_dsi_dcs_send_seq(panel,0x90,0x84);
    panel_dsi_dcs_send_seq(panel,0x91,0x77);
    panel_dsi_dcs_send_seq(panel,0xFF,0x06);
    panel_dsi_dcs_send_seq(panel,0x80,0x10);
    panel_dsi_dcs_send_seq(panel,0xFF,0x07);
    panel_dsi_dcs_send_seq(panel,0x80,0x14);
    panel_dsi_dcs_send_seq(panel,0x81,0x12);
    panel_dsi_dcs_send_seq(panel,0x82,0x02);
    panel_dsi_dcs_send_seq(panel,0x83,0x20);
    panel_dsi_dcs_send_seq(panel,0x84,0x24);
    panel_dsi_dcs_send_seq(panel,0x85,0x0C);
    panel_dsi_dcs_send_seq(panel,0x86,0x56);
    panel_dsi_dcs_send_seq(panel,0x87,0x77);
    panel_dsi_dcs_send_seq(panel,0x88,0x80);
    panel_dsi_dcs_send_seq(panel,0x89,0x33);
    panel_dsi_dcs_send_seq(panel,0x8A,0x00);
    panel_dsi_dcs_send_seq(panel,0x8B,0x04);
    panel_dsi_dcs_send_seq(panel,0x8C,0x09);
    panel_dsi_dcs_send_seq(panel,0x8D,0x40);
    panel_dsi_dcs_send_seq(panel,0x8E,0x40);
    panel_dsi_dcs_send_seq(panel,0x91,0x11);
    panel_dsi_dcs_send_seq(panel,0x92,0x2C);
    panel_dsi_dcs_send_seq(panel,0x93,0x2D);
    panel_dsi_dcs_send_seq(panel,0x94,0x03);
    panel_dsi_dcs_send_seq(panel,0xA0,0x0A);
    panel_dsi_dcs_send_seq(panel,0xA2,0x13);
    panel_dsi_dcs_send_seq(panel,0xFF,0x00);
    panel_dsi_dcs_send_seq(panel,0x11,0x00);
    aic_delay_ms(600);
    panel_dsi_dcs_send_seq(panel,0x29,0x00);
    aic_delay_ms(100);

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
    .pixelclock = VMAXC56_PIXELCLOCK,
    .hactive = VMAXC56_HACTIVE,
    .hfront_porch = VMAXC56_HFP,
    .hback_porch = VMAXC56_HBP,
    .hsync_len = VMAXC56_HSW,

    .vactive = VMAXC56_VACTIVE,
    .vfront_porch = VMAXC56_VFP,
    .vback_porch = VMAXC56_VBP,
    .vsync_len = VMAXC56_VSW,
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

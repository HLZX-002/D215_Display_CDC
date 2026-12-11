/*
 * Copyright (c) 2026, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Board        : SY701_D2
 * Screen model : VMAXA27
 * Size         : 7 inch
 * Resolution   : 1024 x 600
 * Interface    : MIPI DSI
 * Panel IC     : DSI init table
 *
 * Ported from the shared multi-screen driver:
 *   bsp/artinchip/drv/display/panel/panel_dsi_jd9365.c
 *   branch AIC_SCREEN_VMAXA27_7
 * Timing / DSI / GPIO values are the AIC_SCREEN_VMAXA27_7 defaults in Kconfig.display.
 *
 * This file is self-contained: it owns all timing, DSI link and GPIO
 * power-on parameters for this physical panel.  The registry symbol
 * dsi_jd9365 is kept so panel_com.c needs no change.  The screen SN
 * stays with VMAXA27 in screen_sn_config.h.
 */

#include "../panel_com.h"
#include "../panel_dsi.h"
#include <aic_hal.h>

/* ---- SY701_D2 board panel control pins ---- */
#define VMAXA27_RESET_PIN        "PE.6"
#define VMAXA27_ON_PIN           "PE.2"
#define VMAXA27_IOVCC_PIN        "PE.1"

/* ---- Fixed timing for VMAXA27 1024 x 600 ---- */
#define VMAXA27_PIXELCLOCK  60000000
#define VMAXA27_HACTIVE     1024
#define VMAXA27_HFP         240
#define VMAXA27_HBP         200
#define VMAXA27_HSW         40
#define VMAXA27_VACTIVE     600
#define VMAXA27_VFP         30
#define VMAXA27_VBP         20
#define VMAXA27_VSW         4

static struct gpio_desc reset_gpio, on_gpio, iovcc_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&reset_gpio, VMAXA27_RESET_PIN);
    panel_get_gpio(&on_gpio, VMAXA27_ON_PIN);
    panel_get_gpio(&iovcc_gpio, VMAXA27_IOVCC_PIN);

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

    panel_dsi_dcs_send_seq(panel,0x30,0x00);
    panel_dsi_dcs_send_seq(panel,0xF7,0x49,0x61,0x02,0x00);
    panel_dsi_dcs_send_seq(panel,0x30,0x01);
    panel_dsi_dcs_send_seq(panel,0x04,0x0C);
    panel_dsi_dcs_send_seq(panel,0x05,0x08);
    panel_dsi_dcs_send_seq(panel,0x0B,0x13);
    panel_dsi_dcs_send_seq(panel,0x20,0x04); //r_lansel_sel_reg //A2 add 设置lanes要打开，0b才能生效
    panel_dsi_dcs_send_seq(panel,0x1F,0x00); //mipi_hs_settle //0x05->0x00 (P7_r01=04)
    panel_dsi_dcs_send_seq(panel,0x23,0x38);
    panel_dsi_dcs_send_seq(panel,0x28,0x18);
    panel_dsi_dcs_send_seq(panel,0x29,0x29);
    panel_dsi_dcs_send_seq(panel,0x2A,0x01);
    panel_dsi_dcs_send_seq(panel,0x2B,0x29);
    panel_dsi_dcs_send_seq(panel,0x2C,0x01);
    panel_dsi_dcs_send_seq(panel,0x30,0x02);
    panel_dsi_dcs_send_seq(panel,0x00,0x05);
    panel_dsi_dcs_send_seq(panel,0x01,0x22);
    panel_dsi_dcs_send_seq(panel,0x02,0x08);
    panel_dsi_dcs_send_seq(panel,0x03,0x12);
    panel_dsi_dcs_send_seq(panel,0x04,0x16);
    panel_dsi_dcs_send_seq(panel,0x05,0x64);
    panel_dsi_dcs_send_seq(panel,0x06,0x00);
    panel_dsi_dcs_send_seq(panel,0x07,0x00);
    panel_dsi_dcs_send_seq(panel,0x08,0x78);
    panel_dsi_dcs_send_seq(panel,0x09,0x00);
    panel_dsi_dcs_send_seq(panel,0x0A,0x04);
    panel_dsi_dcs_send_seq(panel,0x0B,0x16,0x17,0x0B,0x0D,0x0D,0x0D,0x11,0x10,0x07,0x07,0x09);
    panel_dsi_dcs_send_seq(panel,0x0C,0x09,0x1E,0x1E,0x1C,0x1C,0x0D,0x0D,0x0D,0x0D,0x0D,0x0D);
    panel_dsi_dcs_send_seq(panel,0x0D,0x0A,0x05,0x0B,0x0D,0x0D,0x0D,0x11,0x10,0x06,0x06,0x08);
    panel_dsi_dcs_send_seq(panel,0x0E,0x08,0x1F,0x1F,0x1D,0x1D,0x0D,0x0D,0x0D,0x0D,0x0D,0x0D);
    panel_dsi_dcs_send_seq(panel,0x0F,0x0A,0x05,0x0D,0x0B,0x0D,0x0D,0x11,0x10,0x1D,0x1D,0x1F);
    panel_dsi_dcs_send_seq(panel,0x10,0x1F,0x08,0x08,0x06,0x06,0x0D,0x0D,0x0D,0x0D,0x0D,0x0D);
    panel_dsi_dcs_send_seq(panel,0x11,0x16,0x17,0x0D,0x0B,0x0D,0x0D,0x11,0x10,0x1C,0x1C,0x1E);
    panel_dsi_dcs_send_seq(panel,0x12,0x1E,0x09,0x09,0x07,0x07,0x0D,0x0D,0x0D,0x0D,0x0D,0x0D);
    panel_dsi_dcs_send_seq(panel,0x13,0x00,0x00,0x00,0x00);
    panel_dsi_dcs_send_seq(panel,0x14,0x00,0x00,0x41,0x41);
    panel_dsi_dcs_send_seq(panel,0x15,0x00,0x00,0x00,0x00);
    panel_dsi_dcs_send_seq(panel,0x17,0x00);
    panel_dsi_dcs_send_seq(panel,0x18,0x85);
    panel_dsi_dcs_send_seq(panel,0x19,0x06,0x09);
    panel_dsi_dcs_send_seq(panel,0x1A,0x05,0x08);
    panel_dsi_dcs_send_seq(panel,0x1B,0x0A,0x04);
    panel_dsi_dcs_send_seq(panel,0x26,0x00);
    panel_dsi_dcs_send_seq(panel,0x27,0x00);
    panel_dsi_dcs_send_seq(panel,0x30,0x06);
    panel_dsi_dcs_send_seq(panel,0x12,0x3F,0x26,0x27,0x35,0x2D,0x34,0x3F,0x3F,0x3F,0x35,0x2A,0x20,0x16,0x08);
    panel_dsi_dcs_send_seq(panel,0x13,0x3F,0x26,0x28,0x35,0x27,0x29,0x29,0x2F,0x35,0x2F,0x26,0x20,0x16,0x08);
    panel_dsi_dcs_send_seq(panel,0x30,0x0A);
    panel_dsi_dcs_send_seq(panel,0x02,0x4F);
    panel_dsi_dcs_send_seq(panel,0x0B,0x40);
    panel_dsi_dcs_send_seq(panel,0x12,0x01);
    panel_dsi_dcs_send_seq(panel,0x30,0x0D);
    panel_dsi_dcs_send_seq(panel,0x0D,0x04); //mipi add //0x0C, 0x04 04=1.8V 0c=2.8v
    panel_dsi_dcs_send_seq(panel,0x10,0x0C);
    panel_dsi_dcs_send_seq(panel,0x11,0x0C);
    panel_dsi_dcs_send_seq(panel,0x12,0x0C);
    panel_dsi_dcs_send_seq(panel,0x13,0x0C);
    panel_dsi_dcs_send_seq(panel,0x30,0x00);
    panel_dsi_dcs_send_seq(panel,0x36,0x03);
    panel_dsi_dcs_send_seq(panel,0x11,0x00);
    aic_delay_ms(120);
    panel_dsi_dcs_send_seq(panel,0x29,0x00);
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
    .pixelclock = VMAXA27_PIXELCLOCK,
    .hactive = VMAXA27_HACTIVE,
    .hfront_porch = VMAXA27_HFP,
    .hback_porch = VMAXA27_HBP,
    .hsync_len = VMAXA27_HSW,

    .vactive = VMAXA27_VACTIVE,
    .vfront_porch = VMAXA27_VFP,
    .vback_porch = VMAXA27_VBP,
    .vsync_len = VMAXA27_VSW,
};

static struct panel_dsi panel_dsi = {
    .mode = DSI_MOD_VID_BURST,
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

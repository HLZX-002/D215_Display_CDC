/*
 * Copyright (c) 2026, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Board        : SY701_D2
 * Screen model : VMAXC57
 * Size         : 7 inch
 * Resolution   : 800 x 1280
 * Interface    : MIPI DSI
 * Panel IC     : DSI init table
 *
 * Ported from the shared multi-screen driver:
 *   bsp/artinchip/drv/display/panel/panel_dsi_jd9365.c
 *   branch AIC_SCREEN_VMAXC57_7
 * Timing / DSI / GPIO values are the AIC_SCREEN_VMAXC57_7 defaults in Kconfig.display.
 *
 * This file is self-contained: it owns all timing, DSI link and GPIO
 * power-on parameters for this physical panel.  The registry symbol
 * dsi_jd9365 is kept so panel_com.c needs no change.  The screen SN
 * stays with VMAXC57 in screen_sn_config.h.
 */

#include "../panel_com.h"
#include "../panel_dsi.h"
#include <aic_hal.h>

/* ---- SY701_D2 board panel control pins ---- */
#define VMAXC57_RESET_PIN        "PE.6"
#define VMAXC57_ON_PIN           "PE.2"
#define VMAXC57_IOVCC_PIN        "PE.1"

/* ---- Fixed timing for VMAXC57 800 x 1280 ---- */
#define VMAXC57_PIXELCLOCK  76500000
#define VMAXC57_HACTIVE     800
#define VMAXC57_HFP         122
#define VMAXC57_HBP         40
#define VMAXC57_HSW         20
#define VMAXC57_VACTIVE     1280
#define VMAXC57_VFP         8
#define VMAXC57_VBP         6
#define VMAXC57_VSW         4

static struct gpio_desc reset_gpio, on_gpio, iovcc_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&reset_gpio, VMAXC57_RESET_PIN);
    panel_get_gpio(&on_gpio, VMAXC57_ON_PIN);
    panel_get_gpio(&iovcc_gpio, VMAXC57_IOVCC_PIN);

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
    panel_dsi_dcs_send_seq(panel,0xE0,0x00);
    panel_dsi_dcs_send_seq(panel, 0xE1, 0x93);
    panel_dsi_dcs_send_seq(panel, 0xE2, 0x65);
    panel_dsi_dcs_send_seq(panel, 0xE3, 0xF8);
    panel_dsi_dcs_send_seq(panel, 0x80, 0x03);
    panel_dsi_dcs_send_seq(panel, 0xE0, 0x04);
    panel_dsi_dcs_send_seq(panel, 0x2D, 0x03);
    panel_dsi_dcs_send_seq(panel, 0xE0, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x00, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x01, 0xA9); // VCOM A8 AE AD
    panel_dsi_dcs_send_seq(panel, 0x03, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x04, 0xA8);
    panel_dsi_dcs_send_seq(panel, 0x17, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x18, 0xB1);
    panel_dsi_dcs_send_seq(panel, 0x19, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x1A, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x1B, 0xB1); // VGMN=0
    panel_dsi_dcs_send_seq(panel, 0x1C, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x1F, 0x3E); // VGH_R = 15V
    panel_dsi_dcs_send_seq(panel, 0x20, 0x2D); // VGL_R = -12V
    panel_dsi_dcs_send_seq(panel, 0x21, 0x2D); // VGL_R2 = -12V
    panel_dsi_dcs_send_seq(panel, 0x22, 0x7E); // PA[6]=0);W_D( PA[5]=0);W_D( PA[4]=0);W_D( PA[0]=0
    panel_dsi_dcs_send_seq(panel, 0x37, 0x19); // SS=1 BGR=1
    panel_dsi_dcs_send_seq(panel, 0x38, 0x05); // JDT=101 zigzag inversion
    panel_dsi_dcs_send_seq(panel,  0x00); // RGB_N_EQ1modify 20140806
    panel_dsi_dcs_send_seq(panel, 0x3A, 0x01); // RGB_N_EQ2modify 20140806
    panel_dsi_dcs_send_seq(panel, 0x3C, 0x78); // SET EQ3 for TE_H
    panel_dsi_dcs_send_seq(panel, 0x3D, 0xFF); // SET CHGEN_OFFmodify 20140827
    panel_dsi_dcs_send_seq(panel, 0x3E, 0xFF); // SET CHGEN_OFFmodify 20140827
    panel_dsi_dcs_send_seq(panel, 0x3F, 0xFF); // SET CHGEN_OFF2modify 20140827
    panel_dsi_dcs_send_seq(panel, 0x40, 0x06); // RSO=800 RGB
    panel_dsi_dcs_send_seq(panel, 0x41, 0xA0); // LN=640->1280 line
    panel_dsi_dcs_send_seq(panel, 0x43, 0x08);
    panel_dsi_dcs_send_seq(panel, 0x44, 0x09);
    panel_dsi_dcs_send_seq(panel, 0x45, 0x28);
    panel_dsi_dcs_send_seq(panel, 0x55, 0x0F); // DCDCM=1111
    panel_dsi_dcs_send_seq(panel, 0x57, 0x89); // VGH_RT=100);W_D( Charge pump Ratio:3*AVDD-VCL
    panel_dsi_dcs_send_seq(panel, 0x58, 0x0A);
    panel_dsi_dcs_send_seq(panel, 0x59, 0x0A); // VCL = -2.5V
    panel_dsi_dcs_send_seq(panel, 0x5A, 0x28); // VGH = 15V
    panel_dsi_dcs_send_seq(panel, 0x5B, 0x19); // VGL = -12V
    panel_dsi_dcs_send_seq(panel, 0x5D, 0x7C);
    panel_dsi_dcs_send_seq(panel, 0x5E, 0x66);
    panel_dsi_dcs_send_seq(panel, 0x5F, 0x56);
    panel_dsi_dcs_send_seq(panel, 0x60, 0x49);
    panel_dsi_dcs_send_seq(panel, 0x61, 0x44);
    panel_dsi_dcs_send_seq(panel, 0x62, 0x34);
    panel_dsi_dcs_send_seq(panel, 0x63, 0x37);
    panel_dsi_dcs_send_seq(panel, 0x64, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x65, 0x36);
    panel_dsi_dcs_send_seq(panel, 0x66, 0x33);
    panel_dsi_dcs_send_seq(panel, 0x67, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x68, 0x4F);
    panel_dsi_dcs_send_seq(panel, 0x69, 0x3D);
    panel_dsi_dcs_send_seq(panel, 0x6A, 0x43);
    panel_dsi_dcs_send_seq(panel, 0x6B, 0x35);
    panel_dsi_dcs_send_seq(panel, 0x6C, 0x30);
    panel_dsi_dcs_send_seq(panel, 0x6D, 0x24);
    panel_dsi_dcs_send_seq(panel, 0x6E, 0x13);
    panel_dsi_dcs_send_seq(panel, 0x6F, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x70, 0x7C);
    panel_dsi_dcs_send_seq(panel, 0x71, 0x66);
    panel_dsi_dcs_send_seq(panel, 0x72, 0x56);
    panel_dsi_dcs_send_seq(panel, 0x73, 0x49);
    panel_dsi_dcs_send_seq(panel, 0x74, 0x44);
    panel_dsi_dcs_send_seq(panel, 0x75, 0x34);
    panel_dsi_dcs_send_seq(panel, 0x76, 0x37);
    panel_dsi_dcs_send_seq(panel, 0x77, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x78, 0x36);
    panel_dsi_dcs_send_seq(panel, 0x79, 0x33);
    panel_dsi_dcs_send_seq(panel, 0x7A, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x7B, 0x4F);
    panel_dsi_dcs_send_seq(panel, 0x7C, 0x3D);
    panel_dsi_dcs_send_seq(panel, 0x7D, 0x43);
    panel_dsi_dcs_send_seq(panel, 0x7E, 0x35);
    panel_dsi_dcs_send_seq(panel, 0x7F, 0x30);
    panel_dsi_dcs_send_seq(panel, 0x80, 0x24);
    panel_dsi_dcs_send_seq(panel, 0x81, 0x13);
    panel_dsi_dcs_send_seq(panel, 0x82, 0x00);
    panel_dsi_dcs_send_seq(panel, 0xE0, 0x02);
    panel_dsi_dcs_send_seq(panel, 0x00, 0x45); // 0x05
    panel_dsi_dcs_send_seq(panel, 0x01, 0x45); // 0x05
    panel_dsi_dcs_send_seq(panel, 0x02, 0x44); // 0x04
    panel_dsi_dcs_send_seq(panel, 0x03, 0x44); // 0x04
    panel_dsi_dcs_send_seq(panel, 0x04, 0x47); // 0x07
    panel_dsi_dcs_send_seq(panel, 0x05, 0x47); // 0x07
    panel_dsi_dcs_send_seq(panel, 0x06, 0x46); // 0x06
    panel_dsi_dcs_send_seq(panel, 0x07, 0x46); // 0x06
    panel_dsi_dcs_send_seq(panel, 0x08, 0x40); // 0x00
    panel_dsi_dcs_send_seq(panel, 0x09, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x0A, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x0B, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x0C, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x0D, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x0E, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x0F, 0x41); // 0x01
    panel_dsi_dcs_send_seq(panel, 0x10, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x11, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x12, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x13, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x14, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x15, 0x1F); // 0x1F
    panel_dsi_dcs_send_seq(panel, 0x16, 0x45);
    panel_dsi_dcs_send_seq(panel, 0x17, 0x45);
    panel_dsi_dcs_send_seq(panel, 0x18, 0x44);
    panel_dsi_dcs_send_seq(panel, 0x19, 0x44);
    panel_dsi_dcs_send_seq(panel, 0x1A, 0x47);
    panel_dsi_dcs_send_seq(panel, 0x1B, 0x47);
    panel_dsi_dcs_send_seq(panel, 0x1C, 0x46);
    panel_dsi_dcs_send_seq(panel, 0x1D, 0x46);
    panel_dsi_dcs_send_seq(panel, 0x1E, 0x40);
    panel_dsi_dcs_send_seq(panel, 0x1F, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x20, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x21, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x22, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x23, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x24, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x25, 0x41);
    panel_dsi_dcs_send_seq(panel, 0x26, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x27, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x28, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x29, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x2A, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x2B, 0x1F);
    panel_dsi_dcs_send_seq(panel, 0x58, 0x40); // TGEQL; Initial porch
    panel_dsi_dcs_send_seq(panel, 0x5B, 0x10); // STV number =4; STV_S0[10:8]
    panel_dsi_dcs_send_seq(panel, 0x5C, 0x06); // STV_S0[7:0] =
    panel_dsi_dcs_send_seq(panel, 0x5D, 0x20); // STV_W=4 ; STV_S1=0; 1h timing
    panel_dsi_dcs_send_seq(panel, 0x5E, 0x01); // STV_S2 =1; 1h timing
    panel_dsi_dcs_send_seq(panel, 0x5F, 0x02); // STV_S3 =2; 1h timing
    panel_dsi_dcs_send_seq(panel, 0x63, 0x62); // SETV_ON
    panel_dsi_dcs_send_seq(panel, 0x64, 0x62); // SETV_OFF
    panel_dsi_dcs_send_seq(panel, 0x67, 0x32); // CKV0_NUM[3:0]=8; CKV0_W[3:0]=4
    panel_dsi_dcs_send_seq(panel, 0x68, 0x08); // 0x06
    panel_dsi_dcs_send_seq(panel, 0x69, 0x62);
    panel_dsi_dcs_send_seq(panel, 0x6A, 0x66); // 66 CLK Falling to Source Falling time 3us
    panel_dsi_dcs_send_seq(panel, 0x6B, 0x08);
    panel_dsi_dcs_send_seq(panel, 0x6C, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x6D, 0x04); // GEQ_GGND1
    panel_dsi_dcs_send_seq(panel, 0x6E, 0x04); // GEQ_GGND2
    panel_dsi_dcs_send_seq(panel, 0x6F, 0x88);
    panel_dsi_dcs_send_seq(panel, 0xE0, 0x03);
    panel_dsi_dcs_send_seq(panel, 0x98, 0x3E); // From 2E to 3E; LED_ON
    panel_dsi_dcs_send_seq(panel, 0xE0, 0x04); // ESD protect
    panel_dsi_dcs_send_seq(panel, 0x09, 0x10);
    panel_dsi_dcs_send_seq(panel, 0x2B, 0x2B);
    panel_dsi_dcs_send_seq(panel, 0x2D, 0x03);
    panel_dsi_dcs_send_seq(panel, 0x2E, 0x44);
    panel_dsi_dcs_send_seq(panel, 0xE0, 0x00); // Watch dog
    panel_dsi_dcs_send_seq(panel, 0xE6, 0x02);
    panel_dsi_dcs_send_seq(panel, 0xE7, 0x06);
    panel_dsi_dcs_send_seq(panel, 0x11, 0x00); // SLPOUT
    aic_delay_ms(120);
    panel_dsi_dcs_send_seq(panel, 0x29, 0x00); // DSPON
    aic_delay_ms(5);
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
    .pixelclock = VMAXC57_PIXELCLOCK,
    .hactive = VMAXC57_HACTIVE,
    .hfront_porch = VMAXC57_HFP,
    .hback_porch = VMAXC57_HBP,
    .hsync_len = VMAXC57_HSW,

    .vactive = VMAXC57_VACTIVE,
    .vfront_porch = VMAXC57_VFP,
    .vback_porch = VMAXC57_VBP,
    .vsync_len = VMAXC57_VSW,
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

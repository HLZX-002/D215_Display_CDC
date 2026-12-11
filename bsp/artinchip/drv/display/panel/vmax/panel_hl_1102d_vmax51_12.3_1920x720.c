/*
 * Copyright (c) 2026, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Board        : HL1102
 * Screen model : VMAXA51 (C123HAX) / Z123011-P50-LCM3
 * Size         : 12.3 inch
 * Resolution   : 1920 x 720
 * Interface    : LVDS, dual link
 *
 * Ported from the HL1102 single-screen project:
 *   D215_NorFlash/MIPI/HL1102/VMAXA51_1920x720_12.3_display_cdc_V1.0
 *   bsp/artinchip/drv/display/panel/panel_simple.c
 *
 * This file is self-contained: it owns the panel GPIO power-on sequence and
 * all screen-dependent parameters.  Developers change VMAX51_PANEL_SELECT
 * below to choose the physical screen; timing, LVDS format and link swap all
 * follow that one macro.  No menuconfig parameter editing is needed.
 *
 *   0 = original VMAXA51
 *       jeida-18, 90MHz,  HBP56/HFP120/HSW32, VBP8/VFP12/VSW5, link_swap=1
 *   1 = Z123011-P50-LCM3
 *       vesa-24,  110MHz, HBP/HFP/HSW=200,     VBP6/VFP4/VSW2,  link_swap=0
 *
 * Both screen symbols in Kconfig still compile this same file and keep the
 * same SN/touch/profile.  The C macro is authoritative for panel parameters.
 */

#include "../panel_com.h"

/* ---- Developer screen selection -----------------------------------------
 * 0 = original VMAXA51 (jeida-18), 1 = Z123011-P50-LCM3 (vesa-24).
 * Change only this value and rebuild; every parameter below follows it.
 */
#ifndef VMAX51_PANEL_SELECT
#define VMAX51_PANEL_SELECT    0
#endif

/* ---- HL1102 board panel control pins (screen schematic) ---- */
#define C123HAX_SLEEP_PIN    "PE.7"
#define C123HAX_ON_PIN       "PE.6"
#define C123HAX_RESET_PIN    "PE.11"
#define C123HAX_FCS_PIN      "PE.10"
#define C123HAX_TEST_PIN     "PE.8"
#define C123HAX_IOVCC_PIN    "PE.14"
#define C123HAX_LVDSON_PIN   "PE.15"

/* ---- Timing bound to VMAX51_PANEL_SELECT (MHz / pixel clock domain) ---- */
#if (VMAX51_PANEL_SELECT == 1)
/* Z123011-P50-LCM3 (JD51720TT), vesa-24, dual link.
 * Spec 4.7 typ: f_LVCLK=55.34MHz; HSW/HBP/HFP=100, HDISP=960 (LVCLK);
 * VSW=2, VBP=6, VFP=4, VDISP=720 (Line).  Dual link carries 2 px/LVCLK,
 * so horizontal values are x2 to the pixel-clock domain.
 */
#define VMAX51_PIXELCLOCK    110
#define VMAX51_HACTIVE       1920
#define VMAX51_HBP           200
#define VMAX51_HFP           200
#define VMAX51_HSW           200
#define VMAX51_VACTIVE       720
#define VMAX51_VBP           6
#define VMAX51_VFP           4
#define VMAX51_VSW           2
#define VMAX51_LVDS_MODE     0        /* vesa-24 */
#define VMAX51_LVDS_LINK_SWAP 0
#else
/* Original VMAXA51 timing, jeida-18, dual link. */
#define VMAX51_PIXELCLOCK    90
#define VMAX51_HACTIVE       1920
#define VMAX51_HBP           56
#define VMAX51_HFP           120
#define VMAX51_HSW           32
#define VMAX51_VACTIVE       720
#define VMAX51_VBP           8
#define VMAX51_VFP           12
#define VMAX51_VSW           5
#define VMAX51_LVDS_MODE     2        /* jeida-18 */
#define VMAX51_LVDS_LINK_SWAP 1
#endif

static struct gpio_desc reset_gpio, on_gpio, sleep_gpio, test_gpio,
                        fcs_gpio, iovcc_gpio, lvdson_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&reset_gpio, C123HAX_RESET_PIN);
    panel_get_gpio(&on_gpio, C123HAX_ON_PIN);
    panel_get_gpio(&sleep_gpio, C123HAX_SLEEP_PIN);
    panel_get_gpio(&test_gpio, C123HAX_TEST_PIN);
    panel_get_gpio(&fcs_gpio, C123HAX_FCS_PIN);
    panel_get_gpio(&iovcc_gpio, C123HAX_IOVCC_PIN);
    panel_get_gpio(&lvdson_gpio, C123HAX_LVDSON_PIN);

    panel_gpio_set_value(&on_gpio, 0);
    panel_gpio_set_value(&sleep_gpio, 0);
    panel_gpio_set_value(&test_gpio, 0);
    panel_gpio_set_value(&iovcc_gpio, 0);
    panel_gpio_set_value(&lvdson_gpio, 0);
    panel_gpio_set_value(&fcs_gpio, 1);

    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(120);
    panel_gpio_set_value(&reset_gpio, 0);
    aic_delay_ms(50);
    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(150);
}

static int panel_enable(struct aic_panel *panel)
{
    panel_gpio_init(panel);
    panel_di_enable(panel, 0);
    panel_de_timing_enable(panel, 0);
    panel_gpio_set_value(&sleep_gpio, 1);
    panel_gpio_set_value(&on_gpio, 1);
    panel_backlight_enable(panel, 0);
    return 0;
}

static struct aic_panel_funcs simple_funcs = {
    .prepare = panel_default_prepare,
    .enable = panel_enable,
    .disable = panel_default_disable,
    .unprepare = panel_default_unprepare,
    .register_callback = panel_register_callback,
};

/* Developer tuning point: edit the VMAX51_* macros above to tune a specific
 * screen, or adjust this timing_custom table directly for quick experiments.
 * VMAX51_PIXELCLOCK is in MHz; .pixelclock below is converted to Hz.
 */
static struct display_timing timing_custom = {
    .pixelclock   = VMAX51_PIXELCLOCK * 1000000,

    .hactive      = VMAX51_HACTIVE,
    .hback_porch  = VMAX51_HBP,
    .hfront_porch = VMAX51_HFP,
    .hsync_len    = VMAX51_HSW,

    .vactive      = VMAX51_VACTIVE,
    .vback_porch  = VMAX51_VBP,
    .vfront_porch = VMAX51_VFP,
    .vsync_len    = VMAX51_VSW,

    .flags        = AIC_DISPLAY_FLAGS,
};

#ifdef AIC_DISP_LVDS
static struct panel_lvds lvds = {
    .mode      = VMAX51_LVDS_MODE,
    .link_mode = AIC_LVDS_LINK_MODE,
    .link_swap = VMAX51_LVDS_LINK_SWAP,
    .lanes     = { AIC_LVDS_LINK0_LANES, AIC_LVDS_LINK1_LANES },
    .pols      = { AIC_LVDS_LINK0_POL, AIC_LVDS_LINK1_POL },
};

static struct panel_desc lvds_desc[] = {
    [0] = {
        .name = "custom",
        .lvds = &lvds,
        .timings = &timing_custom,
        .funcs = &simple_funcs,
    },
};

struct aic_panel aic_panel_lvds = {
    .name = "panel-lvds-vmaxa51",
    .desc = lvds_desc,
    .match_num = ARRAY_SIZE(lvds_desc),
    .match_id = 0,
    .connector_type = AIC_LVDS_COM,
};
#endif

/*
 * Copyright (c) 2024, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date              Notes
 * 2024-11-18        the first version
 */

#ifndef __C123HAX022_H__
#define __C123HAX022_H__

#include <stdbool.h>
#include <aic_hal_gpio.h>
#include <aic_drv_gpio.h>
#include "drivers/touch.h"

#define C123HAX022_SALVE_ADDR        0x2C
#define C123HAX022_MAX_TOUCH         5
#define C123HAX022_POINT_LEN         7

/* Runtime mode flags owned by the USB CDC template.  CDC coordinate reports
 * are emitted only while in CDC mode; the raw rt_touch_data is always kept
 * for the HID desktop-touch path, so the two paths never interfere. */
extern volatile bool s_in_display_mode;
extern volatile bool touch_data_enabled;
extern void send_touch_data(int8_t id, int16_t x, int16_t y, bool is_down);

#endif

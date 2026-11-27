/*
Copyright 2022 @Yowkees
Copyright 2022 MURAOKA Taro (aka KoRoN, @kaoriya)

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

// Key matrix parameters
#define MATRIX_ROWS (4 * 2) // split keyboard
#define MATRIX_COLS 6
// Left side (default)
#define MATRIX_ROW_PINS {GP29, GP28, GP27, GP26}
#define MATRIX_COL_PINS {GP4, GP5, GP6, GP7, GP8, GP9}
// Right side (GP26 -> GP10)
#define MATRIX_ROW_PINS_RIGHT {GP29, GP28, GP27, GP10}

#define MATRIX_MASKED
#define DEBOUNCE 5
#define DIODE_DIRECTION COL2ROW

// Split parameters
#define SERIAL_USART_TX_PIN GP1
// Upstream keyball39: SPLIT_HAND_MATRIX_GRID F6, B5 (+ LOW_IS_LEFT on RP2040)
#define SPLIT_HAND_MATRIX_GRID GP27, GP9
#define SPLIT_HAND_MATRIX_GRID_LOW_IS_LEFT
#ifdef OLED_ENABLE
#define SPLIT_OLED_ENABLE
#endif
// #define SPLIT_USB_DETECT
// #define SPLIT_USB_TIMEOUT       500

#define SPLIT_TRANSACTION_IDS_KB                                               \
  KEYBALL_GET_INFO, KEYBALL_GET_MOTION, KEYBALL_SET_CPI

// RGB LED settings
#define WS2812_DI_PIN GP0
#ifdef RGBLIGHT_ENABLE
#define RGBLIGHT_LED_COUNT 60
#define RGBLED_SPLIT {30, 30} // (30 + 29)
#ifndef RGBLIGHT_LIMIT_VAL
#define RGBLIGHT_LIMIT_VAL 150 // limitated for power consumption
#endif
#ifndef RGBLIGHT_VAL_STEP
#define RGBLIGHT_VAL_STEP 15
#endif
#ifndef RGBLIGHT_HUE_STEP
#define RGBLIGHT_HUE_STEP 17
#endif
#ifndef RGBLIGHT_SAT_STEP
#define RGBLIGHT_SAT_STEP 17
#endif
#define RGBLIGHT_DEFAULT_MODE RGBLIGHT_MODE_RAINBOW_SWIRL
#endif
#ifdef RGB_MATRIX_ENABLE
#define RGB_MATRIX_SPLIT {30, 30}
#endif

#ifndef OLED_FONT_H
#define OLED_FONT_H "keyboards/kangjun/lib/logofont/logofont.c"
#define OLED_FONT_START 32
#define OLED_FONT_END 195
#endif

#if !defined(LAYER_STATE_8BIT) && !defined(LAYER_STATE_16BIT) &&               \
    !defined(LAYER_STATE_32BIT)
#define LAYER_STATE_16BIT
#endif

#define SPI_DRIVER SPID0
#define SPI_SCK_PIN GP22
#define SPI_MISO_PIN GP20
#define SPI_MOSI_PIN GP23

#define PMW33XX_CS_PIN GP21

// Trackball is on the right side
#define POINTING_DEVICE_RIGHT
#define SPLIT_POINTING_ENABLE
#define POINTING_DEVICE_INVERT_X
#define POINTING_DEVICE_INVERT_Y

#define DYNAMIC_KEYMAP_LAYER_COUNT 7

#define TAPPING_TERM 150
#define TAPPING_TERM_PER_KEY
#define COMBO_TERM 50
#define COMBO_ONLY_FROM_LAYER 0
#define QUICK_TAP_TERM 0

#define KEYBALL_SCROLLSNAP_ENABLE 2
#define SEMOI_ENABLE
// #define SEMOI_TARGET_LAYER 2
// #define TAP_DANCE_ENABLE 1

#define LEADER_TIMEOUT 500

#define SELECT_WORD_TIMEOUT 2000
#define MAC_HOTKEYS

#define MAX_DEFERRED_EXECUTORS 10

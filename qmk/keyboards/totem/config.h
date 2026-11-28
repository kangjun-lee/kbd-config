// Copyright 2022 GEIST @geigeigeist
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// Matrix configuration
#define MATRIX_ROWS 8
#define MATRIX_COLS 5

// Serial communication (half-duplex for TRS cable)
#define SERIAL_USART_TX_PIN GP0

// Split keyboard - auto-detect USB side
#define SPLIT_USB_DETECT
#define SPLIT_USB_TIMEOUT 2000
#define SPLIT_USB_TIMEOUT_POLL 10
#define EE_HANDS

// Bootloader
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 500U

// Timing settings
#define DEBOUNCE 5
#define TAPPING_TERM 150
#define TAPPING_TERM_PER_KEY
#define COMBO_TERM 20
#define COMBO_ONLY_FROM_LAYER 0
#define COMBO_SHOULD_TRIGGER
#define QUICK_TAP_TERM 0

// Layer configuration
#if !defined(LAYER_STATE_8BIT) && !defined(LAYER_STATE_16BIT) &&               \
    !defined(LAYER_STATE_32BIT)
#define LAYER_STATE_16BIT
#endif

#define DYNAMIC_KEYMAP_LAYER_COUNT 7

// Leader key
#define LEADER_TIMEOUT 500

// Select word feature
#define SELECT_WORD_TIMEOUT 2000
#define MAC_HOTKEYS

// Deferred execution
#define MAX_DEFERRED_EXECUTORS 10

// Semoi (Korean input)
#define SEMOI_ENABLE

// Xiao RP2040 NeoPixel
#define WS2812_DI_PIN GP12
#define WS2812_POWER_PIN GP11
#define RGBLIGHT_LED_COUNT 1

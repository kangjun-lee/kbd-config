// Copyright 2025 my-fi (@my-fi)
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

/*
 * Feature disable options
 *  These options are also useful to firmware size reduction.
 */

/* disable debug print */
// #define NO_DEBUG

/* disable print */
// #define NO_PRINT

/* disable action features */
// #define NO_ACTION_LAYER
// #define NO_ACTION_TAPPING
// #define NO_ACTION_ONESHOT

// ---- Single-hand (right only) build: split 기능 제거 ----
#undef SERIAL_PIO_USE_PIO0
#undef SERIAL_USART_TX_PIN
#undef SPLIT_HAND_PIN

// 우측 보드 단독 사용. (컴파일러에게 명시)
#define MASTER_RIGHT

// 필요시 USB_VBUS_PIN 정의는 유지
#define USB_VBUS_PIN GP28

// #define RGB_DISABLE_WHEN_USB_SUSPENDED
// #define RGB_MATRIX_FRAMEBUFFER_EFFECTS
// #define RGB_MATRIX_KEYPRESSES

#define USB_SUSPEND_WAKEUP_DELAY 200

/* RP2040- and hardware-specific config */
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 500U
#define PICO_XOSC_STARTUP_DELAY_MULTIPLIER 64

#define DYNAMIC_KEYMAP_LAYER_COUNT 6

#define SEMOI_SHORTCUTS_ENABLE
// #define SEMOI_COMPLETE_COMPOSE
#define SEMOI_BACKSPACE_ENABLE
#define SEMOI_ONEHAND_RIGHT_ENABLE 1

#define TAPPING_TERM 150
#define QUICK_TAP_TERM 0

#define MOUSEKEY_DELAY 10
#define MOUSEKEY_INTERVAL 20
#define MOUSEKEY_MOVE_DELTA 8
#define MOUSEKEY_MAX_SPEED 10
#define MOUSEKEY_TIME_TO_MAX 30
#define MOUSEKEY_WHEEL_DELAY 10
#define MOUSEKEY_WHEEL_INTERVAL 80
#define MOUSEKEY_WHEEL_DELTA 1
#define MOUSEKEY_WHEEL_MAX_SPEED 8
#define MOUSEKEY_WHEEL_TIME_TO_MAX 40

// #define SEMOI_AUTO_IEUNG 1

#pragma once

#include "quantum.h"

enum totem_layers {
    LAYER_BASE = 0,
    LAYER_SEMOI,
    LAYER_COLEMAK,
    LAYER_FUNCTION,
    LAYER_NAVIGATION,
    LAYER_WM,
    LAYER_POINTER,
    LAYER_NUMERAL,
    LAYER_SYMBOLS,
    LAYER_CONFIG
};

typedef enum {
    LANG_KO,
    LANG_EN,
    LANG_JP,
} totem_language_t;

enum totem_keycodes {
    TO_LANG_EN = QK_KB_0,
    TO_LANG_KO = QK_KB_1,
    TO_LANG_JP = QK_KB_2,
    TT_BOOTLOADER = QK_KB_3,
    TOTEM_SAFE_RANGE = QK_USER_0,
};

typedef struct {
    totem_language_t language;
} totem_state_t;

extern totem_state_t totem_state;

void set_language(totem_language_t lang);
totem_language_t get_language(void);
bool process_record_totem(uint16_t keycode, keyrecord_t *record);
void matrix_scan_totem(void);

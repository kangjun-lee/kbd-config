// https://github.com/qmk-combos/combos/blob/master/g/keymap_combo.h

#include "totem/totem_common.h"

#define COL_Q KC_Q
#define COL_W KC_W
#define COL_E KC_K
#define COL_R KC_S
#define COL_T KC_F

#define COL_A KC_A
#define COL_S KC_D
#define COL_D KC_V
#define COL_F KC_E
#define COL_G KC_G

#define COL_Z KC_Z
#define COL_X KC_X
#define COL_C KC_C
#define COL_V KC_B
#define COL_B KC_T

#define COL_Y KC_O
#define COL_U KC_I
#define COL_I KC_L
#define COL_O KC_SCLN
#define COL_P KC_R

#define COL_H KC_M
#define COL_J KC_Y
#define COL_K KC_N
#define COL_L KC_U
#define COL_SCLN KC_P

#define COL_N KC_J
#define COL_M KC_H

// Keymap helpers

#define K_ENUM(name, key, ...) name,
#define K_DATA(name, key, ...) const uint16_t PROGMEM cmb_##name[] = {__VA_ARGS__, COMBO_END};
#define K_COMB(name, key, ...) [name] = COMBO(cmb_##name, key),

#define A_ENUM(name, string, ...) name,
#define A_DATA(name, string, ...) const uint16_t PROGMEM cmb_##name[] = {__VA_ARGS__, COMBO_END};
#define A_COMB(name, string, ...) [name] = COMBO_ACTION(cmb_##name),
#define A_ACTI(name, string, ...)         \
    case name:                            \
        if (pressed) SEND_STRING(string); \
        break;
#define BLANK(...)

// Generate data needed for combos/actions
// Create Enum
#undef COMB
#undef SUBS
#define COMB K_ENUM
#define SUBS A_ENUM
enum combos {
#include "combos.def"
};

// Bake combos into mem
#undef COMB
#undef SUBS
#define COMB K_DATA
#define SUBS A_DATA
#include "combos.def"
#undef COMB
#undef SUBS

// Fill combo array
#define COMB K_COMB
#define SUBS A_COMB
combo_t key_combos[] = {
#include "combos.def"
};
#undef COMB
#undef SUBS

// Export length to combo module
int COMBO_LEN = sizeof(key_combos) / sizeof(key_combos[0]);

// Fill QMK hook
#define COMB BLANK
#define SUBS A_ACTI
void process_combo_event(uint16_t combo_index, bool pressed) {
    switch (combo_index) {
#include "combos.def"
    }
}
#undef COMB
#undef SUBS

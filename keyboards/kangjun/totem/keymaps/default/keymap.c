#include QMK_KEYBOARD_H
#include "quantum.h"

#include "lib/totem/totem_common.h"
#include "lib/totem/semoi.h"
#include "keys.h"
#include "combos.h"
#include "features/select_word.h"

#define ESC_MED LT(LAYER_WM, KC_ESC)
#define SPC_NAV LT(LAYER_NAVIGATION, KC_SPC)
#define TAB_FUN LT(LAYER_FUNCTION, KC_TAB)
#define ENT_SYM LT(LAYER_SYMBOLS, KC_ENT)
#define BSP_NUM LT(LAYER_NUMERAL, KC_BSPC)
#define _L_PTR(KC) LT(LAYER_POINTER, KC)

#define LAYOUT_wrapper(...) LAYOUT(__VA_ARGS__)

#define _HOME_ROW_MOD_GACS( \
    L00, L01, L02, L03, L04,      R04, R03, R02, R01, R00, \
    L10, L11, L12, L13, L14,      R14, R13, R12, R11, R10, \
    ...) \
    L00, L01, L02, L03, L04,      R04, R03, R02, R01, R00, \
    LGUI_T(L10), LALT_T(L11), LCTL_T(L12), LSFT_T(L13), L14, \
    R14, RSFT_T(R13), RCTL_T(R12), LALT_T(R11), RGUI_T(R10), \
    __VA_ARGS__
#define HOME_ROW_MOD_GACS(...) _HOME_ROW_MOD_GACS(__VA_ARGS__)

#define ______________HOME_ROW_GACS_L______________ KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______
#define ______________HOME_ROW_GACS_R______________ _______, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI

enum {
    SELWORD = TOTEM_SAFE_RANGE,
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [LAYER_BASE] = LAYOUT_wrapper(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,         KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        MO(LAYER_POINTER), KC_Z, KC_X, KC_C, KC_V, KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, TO_LANG_EN,
                          ESC_MED, SPC_NAV, TAB_FUN,      ENT_SYM, KC_BSPC, SELWORD
    ),

    [LAYER_SEMOI] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,         KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        MO(LAYER_POINTER), _L_PTR(KC_Z), KC_X, KC_C, KC_V, KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  _L_PTR(KC_SLSH), TO_LANG_EN,
                          ESC_MED, SPC_NAV, TAB_FUN,      ENT_SYM, BSP_NUM, KC_LGUI
    )),

    [LAYER_COLEMAK] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
        KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,         KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN,
        KC_A,    KC_R,    KC_S,    KC_T,    KC_G,         KC_M,    KC_N,    KC_E,    KC_I,    KC_O,
        MO(LAYER_POINTER), _L_PTR(KC_Z), KC_X, KC_C, KC_D, KC_V,    KC_K,    KC_H,    KC_COMM, KC_DOT,  _L_PTR(KC_SLSH), TO_LANG_KO,
                          ESC_MED, SPC_NAV, TAB_FUN,      ENT_SYM, BSP_NUM, SELWORD
    )),

    [LAYER_FUNCTION] = LAYOUT_wrapper(
        KC_PSCR, KC_F7,   KC_F8,   KC_F9,   KC_F12,       _______, _______, KC_BRID, KC_BRIU, _______,
        KC_SCRL, KC_F4,   KC_F5,   KC_F6,   KC_F11,       KC_MSTP, KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT,
        TG(LAYER_FUNCTION), KC_PAUS, KC_F1, KC_F2, KC_F3, KC_F10, _______, _______, _______, _______, _______, _______,
                          _______, _______, _______,      KC_MUTE, KC_MPLY, _______
    ),

    [LAYER_NAVIGATION] = LAYOUT_wrapper(
        _______, _______, _______, _______, _______,      _______, LCMD(LOPT(KC_LEFT)), LCMD(LOPT(KC_DOWN)), LCMD(LOPT(KC_UP)), LCMD(LOPT(KC_RGHT)),
        ______________HOME_ROW_GACS_L______________,      KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_CAPS,
        TG(LAYER_NAVIGATION), _______, _______, _______, _______, _______, KC_INS, KC_HOME, KC_PGDN, KC_PGUP, KC_END, _______,
                          KC_MUTE, KC_MPLY, _______,      KC_ENT,  KC_BSPC, _______
    ),

    [LAYER_WM] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,         KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        _______, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, _______,
                          _______, _______, _______,      _______, _______, _______
    )),

    [LAYER_POINTER] = LAYOUT_wrapper(
        _______, _______, _______, _______, _______,      _______, _______, MS_UP,   _______, _______,
        ______________HOME_ROW_GACS_L______________,      _______, MS_LEFT, MS_DOWN, MS_RGHT, _______,
        TG(LAYER_POINTER), _______, _______, _______, _______, _______, _______, _______, MS_WHLD, MS_WHLU, _______, TG(LAYER_POINTER),
                          MS_BTN2, MS_BTN1, MS_BTN3,      MS_BTN3, MS_BTN1, _______
    ),

    [LAYER_NUMERAL] = LAYOUT_wrapper(
        KC_LBRC, KC_7,    KC_8,    KC_9,    KC_RBRC,      _______, _______, _______, _______, _______,
        KC_QUOT, KC_4,    KC_5,    KC_6,    KC_EQL,       ______________HOME_ROW_GACS_R______________,
        TG(LAYER_NUMERAL), KC_GRV, KC_1, KC_2, KC_3, KC_BSLS, _______, _______, _______, _______, _______, _______,
                          KC_DOT,  KC_0,    KC_MINS,      _______, _______, _______
    ),

    [LAYER_SYMBOLS] = LAYOUT_wrapper(
        KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,      _______, _______, _______, _______, _______,
        KC_DQUO, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS,      ______________HOME_ROW_GACS_R______________,
        TG(LAYER_SYMBOLS), KC_TILD, KC_EXLM, KC_AT, KC_HASH, KC_PIPE, _______, _______, _______, _______, _______, _______,
                          KC_LPRN, KC_RPRN, KC_UNDS,      _______, _______, _______
    ),

    [LAYER_CONFIG] = LAYOUT_wrapper(
        TO(LAYER_SEMOI), TT_BOOTLOADER, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______,
        TG(LAYER_POINTER), _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, TG(LAYER_POINTER),
                          TG(LAYER_WM), TG(LAYER_NAVIGATION), TG(LAYER_FUNCTION), TG(LAYER_SYMBOLS), TG(LAYER_NUMERAL), _______
    ),
};
// clang-format on

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_totem(keycode, record)) {
        return false;
    }

    if (!process_select_word(keycode, record, SELWORD)) {
        return false;
    }

    if (layer_state_is(LAYER_WM)) {
        bool is_modtap_key = keycode >= QK_MODS;
        uint16_t keycode_without_mod = keycode & 0xFF;
        if (record->event.pressed && (!is_modtap_key || (is_modtap_key && record->tap.count == 1))) {
            register_code(KC_F13);
            register_code(keycode_without_mod);
            return false;
        }
        if (!record->event.pressed && (!is_modtap_key || (is_modtap_key && record->tap.count == 1))) {
            unregister_code(KC_F13);
            unregister_code(keycode_without_mod);
            return false;
        }
    }

    if (keycode == LT(LAYER_WM, KC_ESC) && !record->event.pressed && record->tap.count == 1) {
        set_language(LANG_EN);
        tap_code16(KC_ESC);
        return false;
    }

    if (layer_state_is(LAYER_SEMOI) && process_record_semoi(keycode, record)) {
        return false;
    }

    return true;
}



void matrix_scan_user(void) {
    select_word_task();
    matrix_scan_totem();
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case QK_TAP_DANCE ... QK_TAP_DANCE_MAX:
            return 275;
        default:
            return TAPPING_TERM;
    }
}

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    if (layer_state_is(LAYER_SEMOI) && combo_index > 2) {
        return false;
    }
    return true;
}

uint16_t get_combo_term(uint16_t index, combo_t *combo) {
    return COMBO_TERM;
}

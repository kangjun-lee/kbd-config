// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "quantum.h"

#include "semoi.h"

enum layers { LAYER_C_BASE = 0, LAYER_C_SEMOI, LAYER_C_COLEMAK, LAYER_C_FUNCTION, LAYER_C_NAVIGATION, LAYER_C_WM, LAYER_C_POINTER, LAYER_C_NUMERAL, LAYER_C_SYMBOLS };

// Define additional macros from Keyball
#define ESC_MED LT(LAYER_C_WM, KC_ESC)
#define SPC_NAV LT(LAYER_C_NAVIGATION, KC_SPC)
#define TAB_FUN LT(LAYER_C_POINTER, KC_TAB)
#define ENT_SYM LT(LAYER_C_SYMBOLS, KC_ENT)
#define BSP_NUM LT(LAYER_C_NUMERAL, KC_BSPC)
#define SELWORD LGUI(KC_D)
#define DOT_SCRL LT(LAYER_C_POINTER, KC_DOT)
#define TEST_KEY KC_NO

#define _C(x) CTL_T(x)
#define _A(x) ALT_T(x)
#define _G(x) GUI_T(x)
#define _LS(x) LSFT_T(x)
#define _RS(x) RSFT_T(x)

#define PT_Z LT(LAYER_C_POINTER, KC_Z)
#define PT_SLSH LT(LAYER_C_POINTER, KC_SLSH)

#define TO_PT TO(LAYER_C_POINTER)
#define TO_BA TO(LAYER_C_BASE)

#define L_PTR(x) LT(LAYER_C_POINTER, x)
#define L_FUN(x) LT(LAYER_C_FUNCTION, x)

#define _HOME_ROW_MOD_GACS(L00, L01, L02, L03, L04, R05, R06, R07, R08, R09, L10, L11, L12, L13, L14, R15, R16, R17, R18, R19, ...) L00, L01, L02, L03, L04, R05, R06, R07, R08, R09, LGUI_T(L10), LALT_T(L11), LCTL_T(L12), LSFT_T(L13), L14, R15, RSFT_T(R16), RCTL_T(R17), LALT_T(R18), RGUI_T(R19), __VA_ARGS__
#define HOME_ROW_MOD_GACS(...) _HOME_ROW_MOD_GACS(__VA_ARGS__)

#define ______________HOME_ROW_GACS_L______________ KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______
#define ______________HOME_ROW_GACS_R______________ _______, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI

#define LAYOUT_wrapper(...) LAYOUT(__VA_ARGS__)

// #ifndef LAYOUT
// #    define LAYOUT(...) LAYOUT(__VA_ARGS__)
// #endif

typedef enum {
    LANG_C_KO,
    LANG_C_EN,
    LANG_C_JP,
} corne_language_t;

typedef struct {
    corne_language_t language;
} corne_t;

corne_t corne = {
    .language = LANG_C_EN,
};

enum {
    TO_LANG_KO = SAFE_RANGE,
    TO_LANG_EN,
    TO_LANG_JP,
#ifdef SEMOI_ONEHAND_RIGHT_ENABLE
    OH_CHO,
    OH_JJ,
#endif
};

// Fix the layout macro - use the correct one for your keyboard
// Changed LAYOUT to LAYOUT_split_3x6_3 which is common for Corne keyboards
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [LAYER_C_BASE] = LAYOUT_wrapper(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                      KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                      KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        L_PTR(KC_Z),    KC_X,    KC_C,    KC_V,    KC_B,                      KC_N,    KC_M,    KC_COMM, KC_DOT,  PT_SLSH,
                                    ESC_MED, SPC_NAV, TAB_FUN, ENT_SYM, BSP_NUM, L_FUN(TO_LANG_KO)
    ),

    [LAYER_C_SEMOI] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                      KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                      KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        L_PTR(KC_Z),    KC_X,    KC_C,    KC_V,    KC_B,                      KC_N,    KC_M,    KC_COMM, KC_DOT,  L_PTR(KC_SLSH),
                                    ESC_MED, SPC_NAV, TAB_FUN, OH_CHO,  OH_JJ,   L_FUN(TO_LANG_EN)
    )),

    [LAYER_C_COLEMAK] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
        KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,                      KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN,
        KC_A,    KC_R,    KC_S,    KC_T,    KC_G,                      KC_M,    KC_N,    KC_E,    KC_I,    KC_O,
        L_PTR(KC_Z),    KC_X,    KC_C,    KC_D,    KC_V,                      KC_K,    KC_H,    KC_COMM, KC_DOT,  L_PTR(KC_SLSH),
                                    ESC_MED, SPC_NAV, TAB_FUN, ENT_SYM, BSP_NUM, L_FUN(TO_LANG_KO)
    )),

    [LAYER_C_FUNCTION] = LAYOUT_wrapper(
        KC_PSCR, KC_F7,   KC_F8,   KC_F9,   KC_F12,                    XXXXXXX, XXXXXXX, KC_BRID, KC_BRIU, XXXXXXX,
        KC_SCRL, KC_F4,   KC_F5,   KC_F6,   KC_F11,                    KC_MSTP, KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT,
        KC_PAUS, KC_F1,   KC_F2,   KC_F3,   KC_F10,                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                    XXXXXXX, KC_MPLY, KC_MUTE, KC_MUTE, KC_MPLY, XXXXXXX
    ),

    [LAYER_C_NAVIGATION] = LAYOUT_wrapper(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                   XXXXXXX, LCMD(LOPT(KC_LEFT)), LCMD(LOPT(KC_DOWN)), LCMD(LOPT(KC_UP)), LCMD(LOPT(KC_RIGHT)),
        ______________HOME_ROW_GACS_L______________,                   KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_CAPS,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                   KC_INS,  KC_HOME, KC_PGDN, KC_PGUP, KC_END,
                                    KC_MUTE, KC_MPLY, XXXXXXX, KC_ENT,  KC_BSPC, XXXXXXX
    ),

    [LAYER_C_WM] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                      KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                      KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                      KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
    )),

    [LAYER_C_POINTER] = LAYOUT_wrapper(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX,    XXXXXXX,    MS_UP,    XXXXXXX,    XXXXXXX,
        ______________HOME_ROW_GACS_L______________,                      XXXXXXX,    MS_LEFT,    MS_DOWN,    MS_RGHT,    KC_LEFT_GUI,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX,    MS_WHLL,    MS_WHLD,    MS_WHLU,    MS_WHLR,
                                    MS_BTN2, MS_BTN1, MS_BTN3, MS_BTN3, MS_BTN1, MS_BTN2
    ),



    [LAYER_C_NUMERAL] = LAYOUT_wrapper(
        KC_LBRC, KC_7,    KC_8,    KC_9,    KC_RBRC,                   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_QUOT, KC_4,    KC_5,    KC_6,    KC_EQL,                    ______________HOME_ROW_GACS_R______________,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_BSLS,                   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                    KC_DOT,  KC_0,    KC_MINS, XXXXXXX, XXXXXXX, XXXXXXX
    ),

    [LAYER_C_SYMBOLS] = LAYOUT_wrapper(
        KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_DQUO, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS,                   ______________HOME_ROW_GACS_R______________,
        KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_PIPE,                   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                    KC_LPRN, KC_RPRN, KC_UNDS, XXXXXXX, XXXXXXX, XXXXXXX
    ),
};
// clang-format on

void set_language(corne_language_t lang) {
    corne.language = lang;

    switch (lang) {
        case LANG_C_KO:
            layer_move(LAYER_C_SEMOI);
            tap_code16(HYPR(KC_F9)); // Send English language switch shortcut
            break;
        case LANG_C_EN:
            layer_move(LAYER_C_COLEMAK);
            tap_code16(HYPR(KC_F10)); // Send Korean language switch shortcut
            break;
        case LANG_C_JP:
            layer_move(LAYER_C_COLEMAK);
            tap_code16(HYPR(KC_F11)); // Send Japanese language switch shortcut
            break;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    printf("keycode: %d\n", keycode);
    if (get_highest_layer(layer_state) == LAYER_C_SEMOI && process_record_semoi(keycode, record)) {
        return false;
    }

    // TODO: mouse keys
    // TODO: homerow
    // TODO: combo

    if (layer_state_is(LAYER_C_BASE) || layer_state_is(LAYER_C_SEMOI)) {
        static const uint16_t colemak_on_keys[6]  = {LGUI_T(KC_A), LALT_T(KC_S), LCTL_T(KC_D), RCTL_T(KC_K), LALT_T(KC_L), RGUI_T(KC_SCLN)};
        static const uint16_t colemak_off_keys[6] = {LGUI_T(KC_A), LALT_T(KC_R), LCTL_T(KC_S), RCTL_T(KC_E), LALT_T(KC_I), RGUI_T(KC_O)};

        for (int i = 0; i < 6; i++) {
            if (record->event.pressed && record->tap.count == 0 && keycode == colemak_on_keys[i]) {
                layer_on(LAYER_C_COLEMAK);
                return true;
            }
            if (!record->event.pressed && record->tap.count == 0 && keycode == colemak_off_keys[i]) {
                layer_off(LAYER_C_COLEMAK);
                return true;
            }
        }
    }

    if (layer_state_is(LAYER_C_WM)) {
        // key is pressed or released. (ignore if modifier activated)
        bool     is_modtab_key       = keycode >= QK_MODS;
        uint16_t keycode_without_mod = keycode & 0xFF;
        if (record->event.pressed && (!is_modtab_key || (is_modtab_key && record->tap.count == 1))) {
            register_code(KC_F13);
            register_code(keycode_without_mod);
            return false;
        }
        if (!record->event.pressed && (!is_modtab_key || (is_modtab_key && record->tap.count == 1))) {
            unregister_code(KC_F13);
            unregister_code(keycode_without_mod);
            return false;
        }
    }

    if (keycode >= QK_MODS && keycode <= QK_MODS_MAX) {
        keycode &= 0xff;
    }

    if (record->event.pressed && record->tap.count == 1) {
#ifdef SEMOI_ONEHAND_RIGHT_ENABLE
        if (keycode == OH_CHO) {
            semoi_set_onehand_phase(ONEHAND_PHASE_CHOSUNG);
            return false;
        } else if (keycode == OH_JJ) {
            semoi_set_onehand_phase(ONEHAND_PHASE_JUNGSUNG_JONGSEONG);
            return false;
        }
#endif
        switch (keycode) {
            case ESC_MED:
                set_language(LANG_C_EN);
                return true;
            case TO_LANG_KO:
            case L_FUN(TO_LANG_KO):
                set_language(LANG_C_KO);
                return false;
            case TO_LANG_EN:
            case L_FUN(TO_LANG_EN):
                set_language(LANG_C_EN);
                return false;
            default:
                return true;
        }
    }

    return true;
}

void matrix_scan_user(void) {
    matrix_scan_semoi();
}

// bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
//     return true;
// }
void keyboard_post_init_user(void) {
#ifdef CONSOLE_ENABLE
    debug_enable = true;
    debug_matrix = true;
#endif
}
#include "totem_common.h"
#include "semoi.h"

totem_state_t totem_state = {
    .language = LANG_EN,
};

void set_language(totem_language_t lang) {
    totem_state.language = lang;

    switch (lang) {
        case LANG_KO:
            layer_move(LAYER_SEMOI);
            tap_code16(HYPR(KC_F9));
            break;
        case LANG_EN:
            layer_move(LAYER_COLEMAK);
            tap_code16(HYPR(KC_F10));
            break;
        case LANG_JP:
            layer_move(LAYER_COLEMAK);
            tap_code16(HYPR(KC_F11));
            break;
    }
}

totem_language_t get_language(void) {
    return totem_state.language;
}

bool process_record_totem(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        switch (keycode) {
            case TO_LANG_KO:
                set_language(LANG_KO);
                return false;
            case TO_LANG_EN:
                set_language(LANG_EN);
                return false;
            case TO_LANG_JP:
                set_language(LANG_JP);
                return false;
            case TT_BOOTLOADER:
                reset_keyboard();
                return false;
        }
    }
    return true;
}

void matrix_scan_totem(void) {
    matrix_scan_semoi();
}

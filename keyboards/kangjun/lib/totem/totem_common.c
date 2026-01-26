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
    // Colemak layer auto-switch when modifier is held (for shortcut keys)
    if (layer_state_is(LAYER_BASE) || layer_state_is(LAYER_SEMOI)) {
        static const uint16_t colemak_on_keys[6]  = {LGUI_T(KC_A), LALT_T(KC_S), LCTL_T(KC_D), RCTL_T(KC_K), LALT_T(KC_L), RGUI_T(KC_SCLN)};
        static const uint16_t colemak_off_keys[6] = {LGUI_T(KC_A), LALT_T(KC_R), LCTL_T(KC_S), RCTL_T(KC_E), LALT_T(KC_I), RGUI_T(KC_O)};

        for (int i = 0; i < 6; i++) {
            if (record->event.pressed && record->tap.count == 0 && keycode == colemak_on_keys[i]) {
                layer_on(LAYER_COLEMAK);
                return true;
            }
            if (!record->event.pressed && record->tap.count == 0 && keycode == colemak_off_keys[i]) {
                layer_off(LAYER_COLEMAK);
                return true;
            }
        }
    }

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

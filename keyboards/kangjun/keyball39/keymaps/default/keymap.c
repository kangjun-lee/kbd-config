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

#include "quantum_keycodes.h"
#include QMK_KEYBOARD_H

#include "quantum.h"

#include "combos.h"
#include "keys.h"

#include "features/select_word.h"

// #include "sm_td.h"

#define ESC_MED LT(LAYER_WM, KC_ESC)
#define SPC_NAV LT(LAYER_NAVIGATION, KC_SPC)
#define TAB_FUN LT(LAYER_FUNCTION, KC_TAB)
#define ENT_SYM LT(LAYER_SYMBOLS, KC_ENT)
#define BSP_NUM LT(LAYER_NUMERAL, KC_BSPC)
#define CONFIG_LT LT(LAYER_CONFIG, KC_BSPC)
#define _L_PTR(KC) LT(LAYER_POINTER, KC)

#define DOT_SCRL LT(LAYER_BASE, KC_DOT)

#define _HOME_ROW_MOD_GACS(L00, L01, L02, L03, L04, R05, R06, R07, R08, R09,   \
                           L10, L11, L12, L13, L14, R15, R16, R17, R18, R19,   \
                           ...)                                                \
  L00, L01, L02, L03, L04, R05, R06, R07, R08, R09, LGUI_T(L10), LALT_T(L11),  \
      LCTL_T(L12), LSFT_T(L13), L14, R15, RSFT_T(R16), RCTL_T(R17),            \
      LALT_T(R18), RGUI_T(R19), __VA_ARGS__
#define HOME_ROW_MOD_GACS(...) _HOME_ROW_MOD_GACS(__VA_ARGS__)

#define ______________HOME_ROW_GACS_L______________                            \
  KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______
#define ______________HOME_ROW_GACS_R______________                            \
  _______, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI

#define LAYOUT_wrapper(...) LAYOUT_right_ball(__VA_ARGS__)

enum {
  SELWORD = QK_USER_0,
  TMUX_P,  // Ctrl+b, p (prev window)
  TMUX_N,  // Ctrl+b, n (next window)
  TMUX_Z,  // Ctrl+b, z (zoom)
  TMUX_PS, // Ctrl+b, ( (prev session)
  TMUX_NS, // Ctrl+b, ) (next session)
};
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  // keymap for default
  [LAYER_BASE] = LAYOUT_wrapper(
    KC_Q       , KC_W     , KC_E     , KC_R     , KC_T     ,                            KC_Y     , KC_U     , KC_I     , KC_O     , KC_P     ,
    KC_A     , KC_S     , KC_D     , KC_F     , KC_G     ,                            KC_H     , KC_J     , KC_K     , KC_L     , KC_SEMICOLON  ,
    KC_Z, KC_X  , KC_C     , KC_V     , KC_B     ,                            KC_N     , KC_M     , KC_COMM  , KC_DOT   , KC_SLSH,
    MO(LAYER_POINTER), SELWORD, KC_NO, ESC_MED, SPC_NAV, TAB_FUN,    ENT_SYM, KC_BSPC,                                  TEST_KEY
  ),

  [LAYER_SEMOI] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
    KC_Q     , KC_W     , KC_E     , KC_R     , KC_T     ,                            KC_Y     , KC_U     , KC_I     , KC_O     , KC_P     ,
    KC_A     , KC_S     , KC_D     , KC_F     , KC_G     ,                            KC_H     , KC_J     , KC_K     , KC_L     , KC_SEMICOLON  ,
    _L_PTR(KC_Z), KC_X     , KC_C     , KC_V     , KC_B     ,                            KC_N     , KC_M     , KC_COMM  , DOT_SCRL   , _L_PTR(KC_SLSH),
    MO(LAYER_POINTER), KC_LGUI, KC_LCTL, ESC_MED, SPC_NAV, TAB_FUN,    ENT_SYM, BSP_NUM,                                   TO_LANG_EN
  )),

  [LAYER_COLEMAK] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
    KC_Q     , KC_W     , KC_F     , KC_P     , KC_B     ,                            KC_J     , KC_L     , KC_U     , KC_Y     , KC_SCLN  ,
    KC_A     , KC_R     , KC_S     , KC_T     , KC_G     ,                            KC_M     , KC_N     , KC_E     , KC_I     , KC_O     ,
    _L_PTR(KC_Z), KC_X, KC_C     , KC_D     , KC_V     ,                 KC_K     , KC_H     , KC_COMM  , DOT_SCRL, _L_PTR(KC_SLSH),
    MO(LAYER_POINTER), SELWORD, KC_NO, ESC_MED, SPC_NAV, TAB_FUN,    ENT_SYM, BSP_NUM,                                   TO_LANG_KO
  )),

  [LAYER_FUNCTION] = LAYOUT_wrapper(
    KC_PSCR   , KC_F7    , KC_F8    , KC_F9    , KC_F12   ,                            _______  , _______  , KC_BRIGHTNESS_DOWN, KC_BRIGHTNESS_UP, _______,
    KC_SCRL   , KC_F4    , KC_F5    , KC_F6    , KC_F11   ,                            KC_MEDIA_STOP, KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT,
    KC_PAUS   , KC_F1    , KC_F2    , KC_F3    , KC_F10   ,                            _______  , _______  , _______  , _______ , _______,
    TG(LAYER_FUNCTION)   , _______  , _______  , _______, _______, _______  ,    KC_AUDIO_MUTE  , KC_MPLY ,                                   _______
  ),

  [LAYER_NAVIGATION] = LAYOUT_wrapper(
    _______   , _______   , _______  , _______  , _______ ,                            _______, LCMD(LOPT(KC_LEFT)), LCMD(LOPT(KC_DOWN)), LCMD(LOPT(KC_UP)), LCMD(LOPT(KC_RIGHT)),
    ______________HOME_ROW_GACS_L______________           ,                            KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, KC_CAPS,
    _______   , _______   , _______  , _______  , _______ ,                            KC_INS, KC_HOME, KC_PGDN, KC_PGUP,  KC_END,
    TG(LAYER_NAVIGATION)   , _______  , _______  , KC_AUDIO_MUTE, KC_MPLY, _______  ,    KC_ENT  , KC_BSPC ,                                   _______
  ),

  [LAYER_WM] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
    KC_Q     , KC_W     , KC_E     , KC_R     , KC_T     ,                            KC_Y     , KC_U     , KC_I     , KC_O     , KC_P     ,
    KC_A     , KC_S     , KC_D     , KC_F     , KC_G     ,                            KC_H     , KC_J     , KC_K     , KC_L     , KC_SEMICOLON  ,
    KC_Z, KC_X     , KC_C     , KC_V     , KC_B     ,                            KC_N     , KC_M     , KC_COMM  , KC_DOT   , KC_SLSH,
     _______  , _______  , _______  ,    _______, _______, _______  ,    _______  , _______ ,                                   _______
  )),

  [LAYER_POINTER] = LAYOUT_wrapper(
    MS_ACL0,   MS_ACL1,    MS_ACL2,    CPI_D100, CPI_I100,       KBC_SAVE, SCRL_DVI, MS_UP,   SCRL_DVD, _______,
    ______________HOME_ROW_GACS_L______________,                 _______, MS_LEFT, MS_DOWN, MS_RGHT, _______,
    _______,    _______,    _______, _______, _______,           SSNP_FRE, SSNP_VRT, SSNP_HOR, SCRL_MO, _______,
    TG(LAYER_POINTER), _______, _______, MS_BTN2, MS_BTN1, MS_BTN3,    MS_BTN3, MS_BTN1,                                   _______
  ),

  [LAYER_NUMERAL] = LAYOUT_wrapper(
    KC_LBRC,    KC_7,    KC_8,    KC_9, KC_RBRC,       _______  , _______  , RCTL_T(KC_U), _______ , _______,
    KC_QUOT,    KC_4,    KC_5,    KC_6,  KC_EQL,       _______  , RSFT_T(KC_N), RSFT_T(KC_E), LALT_T(KC_I), RGUI_T(KC_O),
    KC_GRV,    KC_1,    KC_2,    KC_3, KC_BSLS,        _______  , TMUX_PS  , TMUX_P  , TMUX_N , TMUX_NS,
    TG(LAYER_NUMERAL)   , _______  , _______  , KC_DOT, KC_0, KC_MINS,    _______  , _______ ,                                   _______
  ),

  [LAYER_SYMBOLS] = LAYOUT_wrapper(
    KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,               _______  , _______  , _______  , _______ , _______,
    KC_DQUO, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS,               ______________HOME_ROW_GACS_R______________,
    KC_TILD, KC_EXLM,   KC_AT, KC_HASH, KC_PIPE,               _______  , _______  , _______  , _______ , _______,
    TG(LAYER_SYMBOLS)   , _______  , _______  , KC_LPRN, KC_RPRN, KC_UNDS,    _______  , _______ ,                       _______
  ),

  [LAYER_CONFIG] = LAYOUT_wrapper(
    TO(LAYER_SEMOI),    BOOTLOADER_RP2040,    _______,    _______, _______,        _______  , _______  , _______  , _______ , _______,
    _______,    _______,    _______,    _______, _______,        _______  , _______  , _______  , _______ , _______,
    TG(LAYER_POINTER),    _______,    _______,    _______, _______,        _______  , _______  , _______  , _______ , TG(LAYER_POINTER),
    _______   , _______  , _______  , TG(LAYER_WM), TG(LAYER_NAVIGATION), TG(LAYER_FUNCTION), TG(LAYER_SYMBOLS), TG(LAYER_NUMERAL), _______
  ),
};
// clang-format on
//

layer_state_t layer_state_set_user(layer_state_t state) {
#ifdef CONSOLE_ENABLE
  uprintf("#2>%d\n", state);
#endif
  return state;
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef CONSOLE_ENABLE
  uprintf("#0>%d %d %d %d\n", record->event.key.col, record->event.key.row,
          record->event.pressed, record->tap.count);
#endif
  return true;
}

// ------------------------------------------------------------------------------------------------

#define COMBO_LAYER_BUFFER_SIZE 2
#define COMBO_LAYER_TIMEOUT_MS 300
#define COMBO_LAYER_DEFER_TIME 40

static uint16_t layer_tap_clicked = 0;
static uint16_t keycode_clicked_row = 0;
static uint16_t keycode_clicked_col = 0;
static uint16_t key_timer = 0;

bool process_record_combo_layer(uint16_t keycode, keyrecord_t *record) {
  bool is_layertap_key = keycode >= QK_LAYER_TAP && keycode < QK_LAYER_TAP_MAX;
  const uint8_t layer_num = is_layertap_key ? (keycode & 0x0F00) >> 8 : -1;

  if (is_layertap_key && record->event.pressed) {
    uprintf("layer_tap_clicked = %d\n", layer_num);
    layer_tap_clicked = layer_num;
    if (key_timer == 0) {
      key_timer = timer_read();
    }
    return false;
  }
  if (!is_layertap_key && record->event.pressed) {
    uprintf("non_layertap_key = %d %d\n", record->event.key.row,
            record->event.key.col);
    keycode_clicked_row = record->event.key.row;
    keycode_clicked_col = record->event.key.col;
    return false;
  }

  if (!record->event.pressed && keycode_clicked_row > 0 &&
      layer_tap_clicked > 0) {
    layer_on(layer_tap_clicked);

    tap_code16(
        keymaps[layer_tap_clicked][keycode_clicked_row][keycode_clicked_col]);
    layer_off(layer_tap_clicked);
    keycode_clicked_row = 0;
    keycode_clicked_col = 0;
    layer_tap_clicked = 0;
    key_timer = 0;
    return true;
  } else {
    keycode_clicked_row = 0;
    keycode_clicked_col = 0;
    layer_tap_clicked = 0;
    key_timer = 0;
    return false;
  }

  return false;
}

// ------------------------------------------------------------------------------------------------

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef CONSOLE_ENABLE
  uprintf("#1>%d %d %d %d %d\n", keycode, record->event.key.col,
          record->event.key.row, record->event.pressed, record->tap.count);
#endif
  // if (process_record_combo_layer(keycode, record)) {
  //     return false;
  // }

  // if (!process_smtd(keycode, record)) {
  //     return false;
  // }
  if (!process_select_word(keycode, record, SELWORD)) {
    return false;
  }

  if (layer_state_is(LAYER_WM)) {
    // key is pressed or released. (ignore if modifier activated)
    bool is_modtab_key = keycode >= QK_MODS;
    uint16_t keycode_without_mod = keycode & 0xFF;
    if (record->event.pressed &&
        (!is_modtab_key || (is_modtab_key && record->tap.count == 1))) {
      register_code(KC_F13);
      register_code(keycode_without_mod);
      return false;
    }
    if (!record->event.pressed &&
        (!is_modtab_key || (is_modtab_key && record->tap.count == 1))) {
      unregister_code(KC_F13);
      unregister_code(keycode_without_mod);
      return false;
    }
  }

  switch (keycode) {
  case DOT_SCRL:
    if (!record->tap.count && record->event.pressed) {
      keyball_set_scroll_mode(true);
      return false;
    } else if (!record->tap.count && !record->event.pressed) {
      keyball_set_scroll_mode(false);
      return false;
    }
    return true;

  case TMUX_P:
    if (record->event.pressed) {
      tap_code16(LCTL(KC_B));
      tap_code(KC_P);
    }
    return false;
  case TMUX_N:
    if (record->event.pressed) {
      tap_code16(LCTL(KC_B));
      tap_code(KC_N);
    }
    return false;
  case TMUX_PS:
    if (record->event.pressed) {
      tap_code16(LCTL(KC_B));
      tap_code16(S(KC_9));
    }
    return false;
  case TMUX_NS:
    if (record->event.pressed) {
      tap_code16(LCTL(KC_B));
      tap_code16(S(KC_0));
    }
    return false;
  case TMUX_Z:
    if (record->event.pressed) {
      tap_code16(LCTL(KC_B));
      tap_code(KC_Z);
    }
    return false;
  }

  if (layer_state_is(LAYER_NUMERAL) && record->tap.count &&
      record->event.pressed) {
    switch (keycode) {
    case RCTL_T(KC_U):
      tap_code16(LCTL(KC_B));
      tap_code(KC_UP);
      return false;
    case RSFT_T(KC_N):
      tap_code16(LCTL(KC_B));
      tap_code(KC_LEFT);
      return false;
    case RSFT_T(KC_E):
      tap_code16(LCTL(KC_B));
      tap_code(KC_DOWN);
      return false;
    case LALT_T(KC_I):
      tap_code16(LCTL(KC_B));
      tap_code(KC_RIGHT);
      return false;
    case RGUI_T(KC_O):
      tap_code16(LCTL(KC_B));
      tap_code(KC_Z);
      return false;
    }
  }

  return true;
}

#ifdef OLED_ENABLE

#include "lib/oledkit/oledkit.h"

void oledkit_render_info_user(void) {
  keyball_oled_render_keyinfo();
  keyball_oled_render_ballinfo();
  keyball_oled_render_layerinfo();
}

void oledkit_render_logo_user(void) { keyball_oled_render_bongo(); }
#endif

bool combo_should_trigger(uint16_t combo_index, combo_t *combo,
                          uint16_t keycode, keyrecord_t *record) {
  if (layer_state_is(LAYER_SEMOI) && combo_index > 2) {
    return false;
  }
  return true;
}

uint16_t get_combo_term(uint16_t index, combo_t *combo) {
  switch (index) {
  default:
    return COMBO_TERM;
  }
}

void keyboard_post_init_user(void) {
#ifdef CONSOLE_ENABLE
  debug_enable = true;
  debug_matrix = true;
#endif
}

void matrix_scan_user(void) { select_word_task(); }

// Set a long-ish tapping term for tap-dance keys
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
  case QK_TAP_DANCE ... QK_TAP_DANCE_MAX:
    return 275;
  default:
    return TAPPING_TERM;
  }
}

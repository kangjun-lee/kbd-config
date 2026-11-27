#include QMK_KEYBOARD_H
#include "quantum.h"

#include "combos.h"
#include "features/select_word.h"
#include "keys.h"
#include "lib/totem/semoi.h"
#include "lib/totem/totem_common.h"

#define ESC_MED LT(LAYER_WM, KC_ESC)
#define SPC_NAV LT(LAYER_NAVIGATION, KC_SPC)
#define TAB_FUN LT(LAYER_POINTER, KC_TAB)
#define ENT_SYM LT(LAYER_SYMBOLS, KC_ENT)
#define BSP_NUM LT(LAYER_NUMERAL, KC_BSPC)
#define _L_PTR(KC) LT(LAYER_POINTER, KC)
#define _L_FUN(KC) LT(LAYER_FUNCTION, KC)

#define LAYOUT_wrapper(...) LAYOUT(__VA_ARGS__)

#define _HOME_ROW_MOD_GACS(L00, L01, L02, L03, L04, R04, R03, R02, R01, R00,   \
                           L10, L11, L12, L13, L14, R14, R13, R12, R11, R10,   \
                           ...)                                                \
  L00, L01, L02, L03, L04, R04, R03, R02, R01, R00, LGUI_T(L10), LALT_T(L11),  \
      LCTL_T(L12), LSFT_T(L13), L14, R14, RSFT_T(R13), RCTL_T(R12),            \
      LALT_T(R11), RGUI_T(R10), __VA_ARGS__
#define HOME_ROW_MOD_GACS(...) _HOME_ROW_MOD_GACS(__VA_ARGS__)

#define ______________HOME_ROW_GACS_L______________                            \
  KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______
#define ______________HOME_ROW_GACS_R______________                            \
  _______, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI

enum {
  SELWORD = TOTEM_SAFE_RANGE,
  TMUX_P,  // Ctrl+b, p (prev window)
  TMUX_N,  // Ctrl+b, n (next window)
  TMUX_Z,  // Ctrl+b, z (zoom)
  TMUX_PS, // Ctrl+b, ( (prev session)
  TMUX_NS, // Ctrl+b, ) (next session)
  OH_ENTER,
  OH_STAGE,
  OH_Q, OH_W, OH_E, OH_R, OH_T,
  OH_A, OH_S, OH_D, OH_F, OH_G,
  OH_Z, OH_X, OH_C, OH_V, OH_B,
  OH_FINAL_SS,
};

enum { LAYER_ONEHAND = LAYER_CONFIG + 1 };

static bool onehand_initial = true;
static uint16_t onehand_held;
static uint16_t onehand_chord;
static totem_language_t onehand_previous_language;
static uint32_t onehand_last_activity;

// Physical left-hand QWERTY positions; initials mirror the right hand.
static const uint8_t PROGMEM onehand_keys[2][16] = {
    {KC_Q, KC_W, KC_E, KC_R, KC_T, KC_A, KC_S, KC_D,
     KC_F, KC_G, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_SCLN},
    {KC_NO, KC_O, KC_I, KC_U, KC_Y, KC_NO, KC_L, KC_K,
     KC_J, KC_H, KC_NO, KC_NO, KC_NO, KC_M, KC_N, KC_NO},
};

static void onehand_finish_chord(void) {
  uint8_t keys[8];
  uint8_t count = 0;
  for (uint8_t i = 0; i < 16; i++) {
    if (!(onehand_chord & ((uint16_t)1 << i))) continue;
    uint8_t key = pgm_read_byte(&onehand_keys[onehand_initial][i]);
    if (key == KC_NO) continue;
    if (count == ARRAY_SIZE(keys)) {
      onehand_chord = 0;
      return;
    }
    keys[count++] = key;
  }
  onehand_chord = 0;
  if (count) {
    semoi_type_chord(keys, count);
    onehand_initial = !onehand_initial;
  }
}

static bool process_onehand(uint16_t keycode, keyrecord_t *record) {
  bool active = layer_state_is(LAYER_ONEHAND);
  if (keycode == OH_ENTER) {
    if (record->event.pressed && !active) {
      layer_state_t previous_layers = layer_state;
      onehand_previous_language = get_language();
      onehand_initial = true;
      onehand_held = onehand_chord = 0;
      semoi_type_chord(NULL, 0);
      set_language(LANG_KO);
      layer_state_set(previous_layers | ((layer_state_t)1 << LAYER_ONEHAND));
    }
    return false;
  }
  if (keycode == OH_STAGE) {
    // Do not reinterpret a chord whose keys are still held.
    if (active && record->event.pressed && !onehand_held) {
      onehand_initial = !onehand_initial;
    }
    return false;
  }
  if (keycode >= OH_Q && keycode <= OH_FINAL_SS) {
    if (!active) return false; // Consume releases after the exit chord.
    uint16_t bit = (uint16_t)1 << (keycode - OH_Q);
    if (record->event.pressed) {
      onehand_held |= bit;
      onehand_chord |= bit;
      if ((onehand_held & 0x0F) == 0x0F) {
        layer_state_t previous_layers =
            layer_state & ~((layer_state_t)1 << LAYER_ONEHAND);
        onehand_held = onehand_chord = 0;
        semoi_type_chord(NULL, 0);
        set_language(onehand_previous_language);
        layer_state_set(previous_layers);
      }
    } else {
      onehand_held &= ~bit;
      if (!onehand_held) onehand_finish_chord();
    }
    return false;
  }
  // Preserve releases of layer-taps held before entering the overlay.
  if (active && record->event.pressed) return false;
  return true;
}

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [LAYER_BASE] = LAYOUT_wrapper(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,         KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        MO(LAYER_POINTER), KC_Z, KC_X, KC_C, KC_V, KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, TO_LANG_EN,
                          ESC_MED, SPC_NAV, TAB_FUN,      ENT_SYM, BSP_NUM, SELWORD
    ),

    [LAYER_SEMOI] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,         KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        MO(LAYER_FUNCTION), _L_PTR(KC_Z), KC_X, KC_C, KC_V, KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  _L_PTR(KC_SLSH), TO_LANG_EN,
                          ESC_MED, SPC_NAV, TAB_FUN,      ENT_SYM, BSP_NUM, TO_LANG_EN
    )),

    [LAYER_COLEMAK] = LAYOUT_wrapper(HOME_ROW_MOD_GACS(
        KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,         KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN,
        KC_A,    KC_R,    KC_S,    KC_T,    KC_G,         KC_M,    KC_N,    KC_E,    KC_I,    KC_O,
        MO(LAYER_FUNCTION), _L_PTR(KC_Z), KC_X, KC_C, KC_D, KC_V,    KC_K,    KC_H,    KC_COMM, KC_DOT,  _L_PTR(KC_SLSH), TO_LANG_KO,
                          ESC_MED, SPC_NAV, TAB_FUN,      ENT_SYM, BSP_NUM, TO_LANG_KO
    )),

    [LAYER_FUNCTION] = LAYOUT_wrapper(
        KC_PSCR, KC_F7,   KC_F8,   KC_F9,   KC_F12,       _______, _______, KC_BRID, KC_BRIU, _______,
        KC_SCRL, KC_F4,   KC_F5,   KC_F6,   KC_F11,       KC_MSTP, KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT,
        TG(LAYER_FUNCTION), KC_PAUS, KC_F1, KC_F2, KC_F3, KC_F10, _______, _______, _______, _______, _______, _______,
                          _______, _______, _______,      KC_MUTE, KC_MPLY, _______
    ),

    [LAYER_NAVIGATION] = LAYOUT_wrapper(
        OH_ENTER, _______, _______, _______, _______,      _______, LCMD(LOPT(KC_LEFT)), LCMD(LOPT(KC_DOWN)), LCMD(LOPT(KC_UP)), LCMD(LOPT(KC_RGHT)),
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
        _______, _______, _______, _______, _______,      _______, _______, MS_UP,   TG(LAYER_POINTER), _______,
        ______________HOME_ROW_GACS_L______________,      _______, MS_LEFT, MS_DOWN, MS_RGHT, _______,
        TG(LAYER_POINTER), _______, _______, _______, _______, _______, _______, _______, MS_WHLD, MS_WHLU, _______, TG(LAYER_POINTER),
                          MS_BTN2, MS_BTN1, MS_BTN3,      MS_BTN3, MS_BTN1, _______
    ),

    [LAYER_NUMERAL] = LAYOUT_wrapper(
        KC_LBRC, KC_7,    KC_8,    KC_9,    KC_RBRC,      _______, _______, RCTL_T(KC_U), _______, _______,
        KC_QUOT, KC_4,    KC_5,    KC_6,    KC_EQL,       _______, RSFT_T(KC_N), RSFT_T(KC_E), LALT_T(KC_I), RGUI_T(KC_O),
        TG(LAYER_NUMERAL), KC_GRV, KC_1, KC_2, KC_3, KC_BSLS, _______, TMUX_PS, TMUX_P, TMUX_N, TMUX_NS, QK_BOOT,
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

    [LAYER_ONEHAND] = LAYOUT_wrapper(
        OH_Q, OH_W, OH_E, OH_R, OH_T,                  KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        OH_A, OH_S, OH_D, OH_F, OH_G,                  KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        OH_STAGE, OH_Z, OH_X, OH_C, OH_V, OH_B,        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
                          OH_FINAL_SS, KC_SPC, KC_BSPC,  KC_NO, KC_NO, KC_NO
    ),
};
// clang-format on

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (layer_state_is(LAYER_ONEHAND)) {
    onehand_last_activity = timer_read32();
  }
  if (layer_state_is(LAYER_ONEHAND) &&
      (keycode == KC_SPC || keycode == KC_BSPC)) {
    // Commit any overlapping chord before the edit; bypass other layer handlers.
    if (record->event.pressed) {
      if (onehand_chord) onehand_finish_chord();
      if (keycode == KC_BSPC) onehand_initial = true;
    }
    return true;
  }
  if (!process_onehand(keycode, record)) {
    return false;
  }
  if (!process_record_totem(keycode, record)) {
    return false;
  }

  if (!process_select_word(keycode, record, SELWORD)) {
    return false;
  }

  if (layer_state_is(LAYER_WM)) {
    bool is_modtap_key = keycode >= QK_MODS;
    uint16_t keycode_without_mod = keycode & 0xFF;
    if (record->event.pressed &&
        (!is_modtap_key || (is_modtap_key && record->tap.count == 1))) {
      register_code(KC_F13);
      register_code(keycode_without_mod);
      return false;
    }
    if (!record->event.pressed &&
        (!is_modtap_key || (is_modtap_key && record->tap.count == 1))) {
      unregister_code(KC_F13);
      unregister_code(keycode_without_mod);
      return false;
    }
  }

  if (keycode == LT(LAYER_WM, KC_ESC) && !record->event.pressed &&
      record->tap.count == 1) {
    set_language(LANG_EN);
    tap_code16(KC_ESC);
    return false;
  }

  if (layer_state_is(LAYER_SEMOI) && process_record_semoi(keycode, record)) {
    return false;
  }

  switch (keycode) {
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
  case TMUX_Z:
    if (record->event.pressed) {
      tap_code16(LCTL(KC_B));
      tap_code(KC_Z);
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
  }

  if ((layer_state_is(LAYER_NUMERAL) || layer_state_is(LAYER_SEMOI)) &&
      record->tap.count && record->event.pressed) {
    switch (keycode) {
    case RCTL_T(KC_U):
      tap_code16(LCTL(KC_B));
      tap_code(KC_UP);
      return false;
    case RSFT_T(KC_N):
    case RSFT_T(KC_J):
      tap_code16(LCTL(KC_B));
      tap_code(KC_LEFT);
      return false;
    case RSFT_T(KC_E):
    case RCTL_T(KC_K):
      tap_code16(LCTL(KC_B));
      tap_code(KC_DOWN);
      return false;
    case LALT_T(KC_I):
    case LALT_T(KC_L):
      tap_code16(LCTL(KC_B));
      tap_code(KC_RIGHT);
      return false;
    case RGUI_T(KC_O):
    case RGUI_T(KC_SCLN):
      tap_code16(LCTL(KC_B));
      tap_code(KC_Z);
      return false;
    }
  }

  return true;
}

void keyboard_post_init_user(void) {
  debug_enable = true;
  debug_matrix = false;

  gpio_set_pin_output(WS2812_POWER_PIN);
  gpio_write_pin_high(WS2812_POWER_PIN);
}

layer_state_t layer_state_set_user(layer_state_t state) {
  if (layer_state_cmp(state, LAYER_SEMOI)) {
    rgblight_sethsv_noeeprom(HSV_GREEN);
  } else if (layer_state_cmp(state, LAYER_POINTER)) {
    rgblight_sethsv_noeeprom(HSV_BLUE);
  } else {
    rgblight_sethsv_noeeprom(HSV_OFF);
  }
  return state;
}

void matrix_scan_user(void) {
  select_word_task();
  matrix_scan_totem();
  if (layer_state_is(LAYER_ONEHAND) && !onehand_initial && !onehand_held &&
      timer_elapsed32(onehand_last_activity) >= ONEHAND_IDLE_TIMEOUT_MS) {
    onehand_initial = true;
  }
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
  case QK_TAP_DANCE ... QK_TAP_DANCE_MAX:
    return 275;
  default:
    return TAPPING_TERM;
  }
}

bool combo_should_trigger(uint16_t combo_index, combo_t *combo,
                          uint16_t keycode, keyrecord_t *record) {
  if (layer_state_is(LAYER_ONEHAND)) {
    return false;
  }
  uprintf("combo: %d, layer: %d\n", combo_index, get_highest_layer(layer_state));

  bool is_lang_combo = (combo_index == to_en_qwerty ||
                        combo_index == to_ko_qwerty ||
                        combo_index == to_jp_qwerty);

  if (is_lang_combo && layer_state_is(LAYER_POINTER)) {
    return false;
  }
  return true;
}

uint16_t get_combo_term(uint16_t index, combo_t *combo) { return COMBO_TERM; }

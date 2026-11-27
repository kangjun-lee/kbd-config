/*
 * Semoi chord engine. Tables and typing rules follow qmk-semoi
 * (https://github.com/kangjun-lee/qmk-semoi) with the fixes and Backspace
 * handling from kbd-firmware's QMK keymaps (keyboards/kangjun/lib/totem/semoi.c).
 */

#include "semoi.h"

#include <stddef.h>
#include <string.h>

/* HID keyboard usage IDs, named as in QMK so the tables stay diffable with qmk-semoi. */
#define KC_NO 0x00
#define KC_A 0x04
#define KC_B 0x05
#define KC_C 0x06
#define KC_D 0x07
#define KC_E 0x08
#define KC_F 0x09
#define KC_G 0x0A
#define KC_H 0x0B
#define KC_I 0x0C
#define KC_J 0x0D
#define KC_K 0x0E
#define KC_L 0x0F
#define KC_M 0x10
#define KC_N 0x11
#define KC_O 0x12
#define KC_P 0x13
#define KC_Q 0x14
#define KC_R 0x15
#define KC_S 0x16
#define KC_T 0x17
#define KC_U 0x18
#define KC_V 0x19
#define KC_W 0x1A
#define KC_X 0x1B
#define KC_Y 0x1C
#define KC_Z 0x1D
#define KC_1 0x1E
#define KC_BACKSPACE 0x2A
#define KC_SPC 0x2C
#define KC_SCLN 0x33
#define KC_SEMICOLON KC_SCLN
#define KC_COMMA 0x36
#define KC_DOT 0x37
#define KC_SLASH 0x38
#define KC_RIGHT 0x4F
#define LSFT(kc) (SEMOI_SHIFT | (kc))

#ifdef CONFIG_ZMK_BEHAVIOR_SEMOI_SHORTCUTS
#define SEMOI_SHORTCUTS_ENABLE
#include "semoi_shortcut.h"
#endif

#define LEN(array) (sizeof(array) / sizeof((array)[0]))
#define SEMOI_BUFFER_SIZE 8

typedef enum {
    CHOSUNG_TYPE = 1,
    JUNGSUNG_TYPE,
    JONGSEONG_TYPE,
    DUBEOLSIK_JAUM,
    DUBEOLSIK_MOUM,
} SemoiType;

typedef struct {
    uint8_t from[3];
    uint16_t to[2];
    SemoiType type;
} SemoiLayout;

static const uint8_t chosung_keys[] = {KC_Y, KC_U, KC_I, KC_O, KC_H, KC_J, KC_K, KC_L, KC_N, KC_M};
static const uint8_t jungsung_keys[] = {KC_R, KC_T, KC_D, KC_F, KC_G, KC_C, KC_V, KC_B, KC_DOT};
static const uint8_t jongseong_keys[] = {KC_Q, KC_W, KC_E, KC_A, KC_S, KC_Z, KC_X, KC_SEMICOLON};

#ifdef SEMOI_SHORTCUTS_ENABLE
static const uint8_t dubeolsik_jaum[] = {KC_Q, KC_W, KC_E, KC_R, KC_T, KC_A, KC_S,
                                         KC_D, KC_F, KC_G, KC_Z, KC_X, KC_C, KC_V};
static const uint8_t dubeolsik_moum[] = {KC_Y, KC_U, KC_I, KC_O, KC_P, KC_H,
                                         KC_J, KC_K, KC_L, KC_B, KC_N, KC_M};
#endif

static const SemoiLayout semoi_keymap[] = {
    // 초성
    {{KC_K, 0, 0}, {KC_R, 0}, CHOSUNG_TYPE}, // ㄱ
    {{KC_U, 0, 0}, {KC_S, 0}, CHOSUNG_TYPE}, // ㄴ
    {{KC_I, 0, 0}, {KC_E, 0}, CHOSUNG_TYPE}, // ㄷ
    {{KC_M, 0, 0}, {KC_F, 0}, CHOSUNG_TYPE}, // ㄹ
    {{KC_Y, 0, 0}, {KC_A, 0}, CHOSUNG_TYPE}, // ㅁ
    {{KC_O, 0, 0}, {KC_Q, 0}, CHOSUNG_TYPE}, // ㅂ
    {{KC_N, 0, 0}, {KC_T, 0}, CHOSUNG_TYPE}, // ㅅ
    {{KC_J, 0, 0}, {KC_D, 0}, CHOSUNG_TYPE}, // ㅇ
    {{KC_L, 0, 0}, {KC_W, 0}, CHOSUNG_TYPE}, // ㅈ
    {{KC_H, 0, 0}, {KC_G, 0}, CHOSUNG_TYPE}, // ㅎ

    {{KC_J, KC_K, 0}, {LSFT(KC_R), 0}, CHOSUNG_TYPE}, // ㄲ
    {{KC_J, KC_I, 0}, {LSFT(KC_E), 0}, CHOSUNG_TYPE}, // ㄸ
    {{KC_J, KC_O, 0}, {LSFT(KC_Q), 0}, CHOSUNG_TYPE}, // ㅃ
    {{KC_J, KC_N, 0}, {LSFT(KC_T), 0}, CHOSUNG_TYPE}, // ㅆ
    {{KC_J, KC_L, 0}, {LSFT(KC_W), 0}, CHOSUNG_TYPE}, // ㅉ
    {{KC_H, KC_L, 0}, {KC_C, 0}, CHOSUNG_TYPE},       // ㅊ
    {{KC_H, KC_K, 0}, {KC_Z, 0}, CHOSUNG_TYPE},       // ㅋ
    {{KC_H, KC_I, 0}, {KC_X, 0}, CHOSUNG_TYPE},       // ㅌ
    {{KC_H, KC_O, 0}, {KC_V, 0}, CHOSUNG_TYPE},       // ㅍ

    // 중성
    {{KC_F, 0, 0}, {KC_K, 0}, JUNGSUNG_TYPE},     // ㅏ
    {{KC_R, 0, 0}, {KC_J, 0}, JUNGSUNG_TYPE},     // ㅓ
    {{KC_C, 0, 0}, {KC_P, 0}, JUNGSUNG_TYPE},     // ㅔ
    {{KC_T, 0, 0}, {KC_U, 0}, JUNGSUNG_TYPE},     // ㅕ
    {{KC_V, 0, 0}, {KC_H, 0}, JUNGSUNG_TYPE},     // ㅗ
    {{KC_DOT, 0, 0}, {KC_DOT, 0}, JUNGSUNG_TYPE}, // . (ㅗ only in combinations)
    {{KC_B, 0, 0}, {KC_N, 0}, JUNGSUNG_TYPE},     // ㅜ
    {{KC_G, 0, 0}, {KC_M, 0}, JUNGSUNG_TYPE},     // ㅡ
    {{KC_D, 0, 0}, {KC_L, 0}, JUNGSUNG_TYPE},     // ㅣ

    {{KC_D, KC_F, 0}, {KC_O, 0}, JUNGSUNG_TYPE},         // ㅐ
    {{KC_DOT, KC_G, 0}, {KC_I, 0}, JUNGSUNG_TYPE},       // ㅑ
    {{KC_V, KC_G, 0}, {KC_I, 0}, JUNGSUNG_TYPE},         // ㅑ
    {{KC_DOT, KC_T, 0}, {LSFT(KC_O), 0}, JUNGSUNG_TYPE}, // ㅒ
    {{KC_V, KC_T, 0}, {LSFT(KC_O), 0}, JUNGSUNG_TYPE},   // ㅒ
    {{KC_DOT, KC_C, 0}, {LSFT(KC_P), 0}, JUNGSUNG_TYPE}, // ㅖ
    {{KC_V, KC_C, 0}, {LSFT(KC_P), 0}, JUNGSUNG_TYPE},   // ㅖ
    {{KC_DOT, KC_F, 0}, {KC_H, KC_K}, JUNGSUNG_TYPE},    // ㅘ
    {{KC_V, KC_F, 0}, {KC_H, KC_K}, JUNGSUNG_TYPE},      // ㅘ
    {{KC_DOT, KC_D, 0}, {KC_H, KC_L}, JUNGSUNG_TYPE},    // ㅚ
    {{KC_V, KC_D, 0}, {KC_H, KC_L}, JUNGSUNG_TYPE},      // ㅚ
    {{KC_DOT, KC_V, 0}, {KC_Y, 0}, JUNGSUNG_TYPE},       // ㅛ
    {{KC_F, KC_R, 0}, {KC_Y, 0}, JUNGSUNG_TYPE},         // ㅛ
    {{KC_DOT, KC_R, 0}, {KC_N, KC_J}, JUNGSUNG_TYPE},    // ㅝ
    {{KC_B, KC_R, 0}, {KC_N, KC_J}, JUNGSUNG_TYPE},      // ㅝ
    {{KC_B, KC_C, 0}, {KC_N, KC_P}, JUNGSUNG_TYPE},      // ㅞ
    {{KC_B, KC_D, 0}, {KC_N, KC_L}, JUNGSUNG_TYPE},      // ㅟ
    {{KC_C, KC_D, 0}, {KC_N, KC_L}, JUNGSUNG_TYPE},      // ㅟ
    {{KC_DOT, KC_B, 0}, {KC_B, 0}, JUNGSUNG_TYPE},       // ㅠ
    {{KC_V, KC_B, 0}, {KC_B, 0}, JUNGSUNG_TYPE},         // ㅠ
    {{KC_D, KC_G, 0}, {KC_M, KC_L}, JUNGSUNG_TYPE},      // ㅢ

    {{KC_DOT, KC_D, KC_F}, {KC_H, KC_O}, JUNGSUNG_TYPE}, // ㅙ
    {{KC_V, KC_D, KC_F}, {KC_H, KC_O}, JUNGSUNG_TYPE},   // ㅙ

    // 종성
    {{KC_X, 0, 0}, {KC_R, 0}, JONGSEONG_TYPE},          // ㄱ
    {{KC_S, 0, 0}, {KC_S, 0}, JONGSEONG_TYPE},          // ㄴ
    {{KC_E, 0, 0}, {KC_F, 0}, JONGSEONG_TYPE},          // ㄹ
    {{KC_Z, 0, 0}, {KC_A, 0}, JONGSEONG_TYPE},          // ㅁ
    {{KC_W, 0, 0}, {KC_Q, 0}, JONGSEONG_TYPE},          // ㅂ
    {{KC_Q, 0, 0}, {KC_T, 0}, JONGSEONG_TYPE},          // ㅅ
    {{KC_A, 0, 0}, {KC_D, 0}, JONGSEONG_TYPE},          // ㅇ
    {{KC_SCLN, 0, 0}, {LSFT(KC_T), 0}, JONGSEONG_TYPE}, // ㅆ

    {{KC_A, KC_E, 0}, {KC_R, 0}, JONGSEONG_TYPE},       // ㄱ
    {{KC_A, KC_X, 0}, {LSFT(KC_R), 0}, JONGSEONG_TYPE}, // ㄲ
    {{KC_X, KC_Q, 0}, {KC_R, KC_T}, JONGSEONG_TYPE},    // ㄳ
    {{KC_S, KC_E, 0}, {KC_S, KC_W}, JONGSEONG_TYPE},    // ㄵ
    {{KC_S, KC_A, 0}, {KC_S, KC_G}, JONGSEONG_TYPE},    // ㄶ
    {{KC_SCLN, KC_Z, 0}, {KC_E, 0}, JONGSEONG_TYPE},    // ㄷ
    {{KC_E, KC_X, 0}, {KC_F, KC_R}, JONGSEONG_TYPE},    // ㄺ
    {{KC_X, KC_Z, 0}, {KC_F, KC_R}, JONGSEONG_TYPE},    // ㄺ
    {{KC_E, KC_Z, 0}, {KC_F, KC_A}, JONGSEONG_TYPE},    // ㄻ
    {{KC_E, KC_W, 0}, {KC_F, KC_Q}, JONGSEONG_TYPE},    // ㄼ
    {{KC_E, KC_Q, 0}, {KC_F, KC_T}, JONGSEONG_TYPE},    // ㄽ
    {{KC_A, KC_Z, 0}, {KC_F, KC_X}, JONGSEONG_TYPE},    // ㄾ
    {{KC_A, KC_W, 0}, {KC_F, KC_V}, JONGSEONG_TYPE},    // ㄿ
    {{KC_SCLN, KC_A, 0}, {KC_F, KC_G}, JONGSEONG_TYPE}, // ㅀ
    {{KC_W, KC_Q, 0}, {KC_Q, KC_T}, JONGSEONG_TYPE},    // ㅄ
    {{KC_A, KC_Q, 0}, {LSFT(KC_T), 0}, JONGSEONG_TYPE}, // ㅆ
    {{KC_SCLN, KC_E, 0}, {KC_W, 0}, JONGSEONG_TYPE},    // ㅈ
    {{KC_SCLN, KC_Q, 0}, {KC_C, 0}, JONGSEONG_TYPE},    // ㅊ
    {{KC_SCLN, KC_X, 0}, {KC_Z, 0}, JONGSEONG_TYPE},    // ㅋ
    {{KC_S, KC_Z, 0}, {KC_X, 0}, JONGSEONG_TYPE},       // ㅌ
    {{KC_SCLN, KC_W, 0}, {KC_V, 0}, JONGSEONG_TYPE},    // ㅍ
    {{KC_SCLN, KC_S, 0}, {KC_G, 0}, JONGSEONG_TYPE},    // ㅎ

    {{KC_SCLN, KC_X, KC_Z}, {KC_R, KC_T}, JONGSEONG_TYPE}, // ㄳ
    {{KC_SCLN, KC_W, KC_Q}, {KC_F, KC_A}, JONGSEONG_TYPE}, // ㄻ
    {{KC_SCLN, KC_E, KC_W}, {KC_X, 0}, JONGSEONG_TYPE},    // ㅌ
};

static uint8_t recent_keys[SEMOI_BUFFER_SIZE];

/* Host IME keystrokes behind the last typed output; Backspace taps this many. */
static uint8_t bs_count;

static SemoiType get_keycode_type(uint8_t keycode) {
    for (size_t i = 0; i < LEN(chosung_keys); i++) {
        if (chosung_keys[i] == keycode) return CHOSUNG_TYPE;
    }
    for (size_t i = 0; i < LEN(jungsung_keys); i++) {
        if (jungsung_keys[i] == keycode) return JUNGSUNG_TYPE;
    }
    for (size_t i = 0; i < LEN(jongseong_keys); i++) {
        if (jongseong_keys[i] == keycode) return JONGSEONG_TYPE;
    }
    return 0;
}

static size_t recent_size(void) {
    size_t size = 0;
    while (size < SEMOI_BUFFER_SIZE && recent_keys[size] != KC_NO) {
        size++;
    }
    return size;
}

/* Shortcut keys are stored ascending, so chords match regardless of press order. */
static void sort_recent_keys(void) {
    for (size_t i = 0; i < SEMOI_BUFFER_SIZE - 1; i++) {
        for (size_t j = 0; j < SEMOI_BUFFER_SIZE - i - 1; j++) {
            if (recent_keys[j] == KC_NO ||
                (recent_keys[j + 1] != KC_NO && recent_keys[j] > recent_keys[j + 1])) {
                uint8_t temp = recent_keys[j];
                recent_keys[j] = recent_keys[j + 1];
                recent_keys[j + 1] = temp;
            }
        }
    }
}

bool semoi_is_key(uint8_t usage) {
    // P is not part of the layout.
    return (usage >= KC_A && usage <= KC_O) || (usage >= KC_Q && usage <= KC_Z) ||
           usage == KC_DOT || usage == KC_SCLN;
}

void semoi_add_key(uint8_t usage) {
    for (size_t i = 0; i < SEMOI_BUFFER_SIZE; i++) {
        if (recent_keys[i] == KC_NO) {
            recent_keys[i] = usage;
            return;
        }
    }
}

bool semoi_has_pending(void) { return recent_keys[0] != KC_NO; }

void semoi_clear(void) { memset(recent_keys, KC_NO, sizeof(recent_keys)); }

void semoi_reset_backspace(void) { bs_count = 0; }

#ifdef SEMOI_SHORTCUTS_ENABLE
static SemoiType get_keycode_type_dubeolsik(uint8_t keycode) {
    for (size_t i = 0; i < LEN(dubeolsik_jaum); i++) {
        if (dubeolsik_jaum[i] == keycode) return DUBEOLSIK_JAUM;
    }
    for (size_t i = 0; i < LEN(dubeolsik_moum); i++) {
        if (dubeolsik_moum[i] == keycode) return DUBEOLSIK_MOUM;
    }
    return 0;
}

static const SemoiShortcut *find_shortcut(size_t size) {
    if (size == 0 || size > SEMOI_SHORTCUT_SIZE) return NULL;

    for (int i = semoi_shortcut_index[size - 1]; i < semoi_shortcut_index[size]; i++) {
        const SemoiShortcut *shortcut = &semoi_shortcut[i];
        if (memcmp(shortcut->shortcuts, recent_keys, size) == 0) return shortcut;
    }
    return NULL;
}

static void type_shortcut(const SemoiShortcut *shortcut) {
    int last_chosung_index = -1;
    bool no_duplicate_moum = false;
    size_t i;

    bs_count = 0;
    for (i = 0; i < LEN(shortcut->dubelsik) && shortcut->dubelsik[i] != 0; i++) {
        uint8_t code = shortcut->dubelsik[i];
        uint8_t keycode = code & ~SHIFT_MASK;

        // Count IME keystrokes of the last syllable; spaces and symbols end a syllable.
        SemoiType keycode_type = get_keycode_type_dubeolsik(keycode);
        if (keycode_type == 0) {
            bs_count++;
            last_chosung_index = -1;
        } else if (keycode_type == DUBEOLSIK_JAUM) {
            no_duplicate_moum = false;
        } else if (keycode_type == DUBEOLSIK_MOUM && !no_duplicate_moum) {
            no_duplicate_moum = true;
            last_chosung_index = (int)i;
            bs_count++;
        }

        semoi_tap((code & SHIFT_MASK) ? LSFT(keycode) : keycode);
    }

    if (last_chosung_index != -1) {
        bs_count += (uint8_t)(i - (size_t)last_chosung_index);
    }
}
#endif

static void type_syllable(bool complete_compose) {
    SemoiType recent_types[SEMOI_BUFFER_SIZE];
    bool is_processed = false;
    uint16_t chosung = 0, jungsung = 0, jungsung2 = 0, jongseong = 0, jongseong2 = 0;

    for (size_t i = 0; i < SEMOI_BUFFER_SIZE; i++) {
        recent_types[i] = get_keycode_type(recent_keys[i]);
    }

    for (size_t i = 0; i < LEN(semoi_keymap); i++) {
        const SemoiLayout *target = &semoi_keymap[i];
        int match_count = 0;
        bool is_match_all = true;

        for (size_t j = 0; j < SEMOI_BUFFER_SIZE && recent_keys[j] != KC_NO; j++) {
            if (recent_types[j] != target->type) continue; // 초성/중성/종성 일치하는 타입만 확인

            if (recent_keys[j] == target->from[0] || recent_keys[j] == target->from[1] ||
                recent_keys[j] == target->from[2]) {
                match_count++;
            } else {
                is_match_all = false;
                break;
            }
        }

        const int required_match_count =
            (target->from[2] != 0 ? 3 : (target->from[1] != 0 ? 2 : 1));
        if (!is_match_all || match_count != required_match_count) continue;

        is_processed = true;
        switch (target->type) {
        case CHOSUNG_TYPE:
            chosung = target->to[0];
            break;
        case JUNGSUNG_TYPE:
            jungsung = target->to[0];
            jungsung2 = target->to[1];
            break;
        case JONGSEONG_TYPE:
            jongseong = target->to[0];
            jongseong2 = target->to[1];
            break;
        default:
            break;
        }
    }

    if (!is_processed) return;

    const uint16_t components[] = {chosung, jungsung, jungsung2, jongseong, jongseong2};
    for (size_t i = 0; i < LEN(components); i++) {
        if (components[i] == 0) continue;
        // An initial starts a new syllable; a vowel/final without one extends the previous.
        bs_count = i == 0 ? 1 : bs_count + 1;
        semoi_tap(components[i]);
    }

    // A lone initial, vowel or final is a single jamo: plain Backspace removes it.
    bool is_single_typing = (chosung != 0 && jungsung == 0 && jongseong == 0) ||
                            (chosung == 0 && jungsung != 0 && jongseong == 0) ||
                            (chosung == 0 && jungsung == 0 && jongseong != 0);
    if (is_single_typing) bs_count = 0;

    if (complete_compose && chosung != 0 && jungsung != 0) {
        semoi_tap(KC_RIGHT);
    }
}

void semoi_commit(bool complete_compose) {
    size_t size = recent_size();
    if (size == 0) return;

    sort_recent_keys();

#ifdef SEMOI_SHORTCUTS_ENABLE
    const SemoiShortcut *shortcut = find_shortcut(size);
    if (shortcut != NULL) {
        type_shortcut(shortcut);
        semoi_clear();
        return;
    }
#endif

    type_syllable(complete_compose);
    semoi_clear();
}

void semoi_backspace(void) {
    if (bs_count == 0) {
        semoi_tap(KC_BACKSPACE);
        return;
    }

    while (bs_count > 0) {
        semoi_tap(KC_BACKSPACE);
        bs_count--;
    }
}

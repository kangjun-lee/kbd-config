#include "semoi.h"

#ifdef SEMOI_SHORTCUTS_ENABLE
#    include "semoi/semoi_shortcut.h"
#endif

#ifndef SEMOI_TIMEOUT_MS
#    define SEMOI_TIMEOUT_MS 300
#endif

#ifndef SEMOI_DEFER_TIME
#    define SEMOI_DEFER_TIME 40
#endif

#define SEMOI_BUFFER_SIZE 8 // Number of keys in `recent` buffer.

#ifdef CONSOLE_ENABLE
#    define DEBUG_PRINT(fmt, ...) uprintf(fmt, ##__VA_ARGS__)
#else
#    define DEBUG_PRINT(fmt, ...)
#endif

#ifdef SEMOI_ONEHAND_RIGHT_ENABLE
// ---------------- One-hand (right) support ----------------------------
static SemoiOneHandPhase current_phase = ONEHAND_PHASE_CHOSUNG;

void semoi_set_onehand_phase(SemoiOneHandPhase phase) {
    current_phase = phase;
}
SemoiOneHandPhase semoi_get_onehand_phase(void) {
    return current_phase;
}

static uint16_t translate_onehand_right(uint16_t kc) {
    switch (kc & 0xFF) {
        // 숫자·기호 등은 변환하지 않는다.
        case KC_Y:
            return KC_T;
        case KC_U:
            return KC_R;
        case KC_I:
            return KC_E;
        case KC_O:
            return KC_W;
        case KC_P:
            return KC_Q;

        case KC_H:
            return KC_G;
        case KC_J:
            return KC_F;
        case KC_K:
            return KC_D;
        case KC_L:
            return KC_S;
        case KC_SCLN:
            return KC_A;

        case KC_N:
            return KC_B;
        case KC_M:
            return KC_V;
        case KC_COMM:
            return KC_C;
        case KC_DOT:
            return KC_X;
        case KC_SLSH:
            return KC_Z;
        default:
            return kc;
    }
}
#endif // SEMOI_ONEHAND_RIGHT_ENABLE

static const char PROGMEM code_to_name[] = {
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', 'R', 'E', 'B', 'T', '_', '-', '=', '[', ']', '\\', '#', ';', '\'', '`', ',', '.', '/',
};

static const char chosung_keys[]  = {KC_Y, KC_U, KC_I, KC_O, KC_P, KC_H, KC_J, KC_K, KC_L, KC_N, KC_M};
static const char jungsung_keys[] = {
    KC_R, KC_T, KC_D, KC_F, KC_G, KC_C, KC_V, KC_B, KC_DOT,
};
static const char jongseong_keys[] = {KC_Q, KC_W, KC_E, KC_A, KC_S, KC_Z, KC_X, KC_SEMICOLON};

static const char dubeolski_jaum[] = {KC_Q, KC_W, KC_E, KC_R, KC_T, KC_A, KC_S, KC_D, KC_F, KC_G, KC_Z, KC_X, KC_C, KC_V};
static const char dubeolski_moum[] = {KC_Y, KC_U, KC_I, KC_O, KC_P, KC_H, KC_J, KC_K, KC_L, KC_B, KC_N, KC_M};

const SemoiLayout semoi_keymap[] = {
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
    {{KC_F, 0, 0}, {KC_K, 0}, JUNGSUNG_TYPE},            // ㅏ
    {{KC_R, 0, 0}, {KC_J, 0}, JUNGSUNG_TYPE},            // ㅓ
    {{KC_C, 0, 0}, {KC_P, 0}, JUNGSUNG_TYPE},            // ㅔ
    {{KC_T, 0, 0}, {KC_U, 0}, JUNGSUNG_TYPE},            // ㅕ
    {{KC_V, 0, 0}, {KC_H, 0}, JUNGSUNG_TYPE},            // ㅗ
    {{KC_DOT, 0, 0}, {KC_DOT, 0}, JUNGSUNG_TYPE},        // ㅗ
    {{KC_B, 0, 0}, {KC_N, 0}, JUNGSUNG_TYPE},            // ㅜ
    {{KC_G, 0, 0}, {KC_M, 0}, JUNGSUNG_TYPE},            // ㅡ
    {{KC_D, 0, 0}, {KC_L, 0}, JUNGSUNG_TYPE},            // ㅣ
                                                         //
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
    {{KC_X, 0, 0}, {KC_R, 0}, JONGSEONG_TYPE},             // ㄱ
    {{KC_S, 0, 0}, {KC_S, 0}, JONGSEONG_TYPE},             // ㄴ
    {{KC_E, 0, 0}, {KC_F, 0}, JONGSEONG_TYPE},             // ㄹ
    {{KC_Z, 0, 0}, {KC_A, 0}, JONGSEONG_TYPE},             // ㅁ
    {{KC_W, 0, 0}, {KC_Q, 0}, JONGSEONG_TYPE},             // ㅂ
    {{KC_Q, 0, 0}, {KC_T, 0}, JONGSEONG_TYPE},             // ㅅ
    {{KC_A, 0, 0}, {KC_D, 0}, JONGSEONG_TYPE},             // ㅇ
    {{KC_SCLN, 0, 0}, {LSFT(KC_T), 0}, JONGSEONG_TYPE},    // ㅆ
                                                           //
    {{KC_A, KC_E, 0}, {KC_R, 0}, JONGSEONG_TYPE},          // ㄱ
    {{KC_A, KC_X, 0}, {LSFT(KC_R), 0}, JONGSEONG_TYPE},    // ㄲ
    {{KC_X, KC_Q, 0}, {KC_R, KC_T}, JONGSEONG_TYPE},       // ㄳ
    {{KC_S, KC_E, 0}, {KC_S, KC_W}, JONGSEONG_TYPE},       // ㄵ
    {{KC_S, KC_A, 0}, {KC_S, KC_G}, JONGSEONG_TYPE},       // ㄶ
    {{KC_SCLN, KC_Z, 0}, {KC_E, 0}, JONGSEONG_TYPE},       // ㄷ
    {{KC_E, KC_X, 0}, {KC_F, KC_R}, JONGSEONG_TYPE},       // ㄺ
    {{KC_X, KC_Z, 0}, {KC_F, KC_R}, JONGSEONG_TYPE},       // ㄺ
    {{KC_E, KC_Z, 0}, {KC_F, KC_A}, JONGSEONG_TYPE},       // ㄻ
    {{KC_E, KC_W, 0}, {KC_F, KC_Q}, JONGSEONG_TYPE},       // ㄼ
    {{KC_E, KC_Q, 0}, {KC_F, KC_T}, JONGSEONG_TYPE},       // ㄽ
    {{KC_A, KC_Z, 0}, {KC_F, KC_X}, JONGSEONG_TYPE},       // ㄾ
    {{KC_A, KC_W, 0}, {KC_F, KC_V}, JONGSEONG_TYPE},       // ㄿ
    {{KC_SCLN, KC_A, 0}, {KC_F, KC_G}, JONGSEONG_TYPE},    // ㅀ
    {{KC_W, KC_Q, 0}, {KC_Q, KC_T}, JONGSEONG_TYPE},       // ㅄ
    {{KC_A, KC_Q, 0}, {LSFT(KC_T), 0}, JONGSEONG_TYPE},    // ㅆ
    {{KC_SCLN, KC_E, 0}, {KC_W, 0}, JONGSEONG_TYPE},       // ㅈ
    {{KC_SCLN, KC_Q, 0}, {KC_C, 0}, JONGSEONG_TYPE},       // ㅊ
    {{KC_SCLN, KC_X, 0}, {KC_Z, 0}, JONGSEONG_TYPE},       // ㅋ
    {{KC_S, KC_Z, 0}, {KC_X, 0}, JONGSEONG_TYPE},          // ㅌ
    {{KC_SCLN, KC_W, 0}, {KC_V, 0}, JONGSEONG_TYPE},       // ㅍ
    {{KC_SCLN, KC_S, 0}, {KC_G, 0}, JONGSEONG_TYPE},       // ㅎ
                                                           //
    {{KC_SCLN, KC_X, KC_Z}, {KC_R, KC_T}, JONGSEONG_TYPE}, // ㄳ
    {{KC_SCLN, KC_W, KC_Q}, {KC_F, KC_A}, JONGSEONG_TYPE}, // ㄻ
    {{KC_SCLN, KC_E, KC_W}, {KC_X, 0}, JONGSEONG_TYPE},    // ㅌ

    // 기타
    {{KC_P, 0, 0}, {KC_DOT, 0}, CHOSUNG_TYPE}, // .
};

static uint16_t  recent_keys[SEMOI_BUFFER_SIZE] = {KC_NO};
static uint16_t  deadline                       = 0;
static SemoiType last_key_type                  = 0;

static uint16_t bs_count = 0;

static SemoiType get_keycode_type(uint16_t keycode) {
    for (int i = 0; i < ARRAY_SIZE(chosung_keys); i++) {
        if (chosung_keys[i] == keycode) return CHOSUNG_TYPE;
    }
    for (int i = 0; i < ARRAY_SIZE(jungsung_keys); i++) {
        if (jungsung_keys[i] == keycode) return JUNGSUNG_TYPE;
    }
    for (int i = 0; i < ARRAY_SIZE(jongseong_keys); i++) {
        if (jongseong_keys[i] == keycode) return JONGSEONG_TYPE;
    }
    return 0;
}

static SemoiType get_keycode_type_dubeolski(uint16_t keycode) {
    for (int i = 0; i < ARRAY_SIZE(dubeolski_jaum); i++) {
        if (dubeolski_jaum[i] == keycode) return DUBEOLSIK_JAUM;
    }
    for (int i = 0; i < ARRAY_SIZE(dubeolski_moum); i++) {
        if (dubeolski_moum[i] == keycode) return DUBEOLSIK_MOUM;
    }
    return 0;
}

static bool is_recent_keys_empty(void) {
    return recent_keys[0] == KC_NO;
}

static void clear_recent_keys(void) {
    for (int i = 0; i < SEMOI_BUFFER_SIZE; i++) {
        recent_keys[i] = KC_NO;
    }
}

static void sort_recent_keys(void) {
    for (size_t i = 0; i < SEMOI_BUFFER_SIZE - 1; i++) {
        for (size_t j = 0; j < SEMOI_BUFFER_SIZE - i - 1; j++) {
            if (recent_keys[j] == 0 || (recent_keys[j + 1] != 0 && recent_keys[j] > recent_keys[j + 1])) {
                uint16_t temp      = recent_keys[j];
                recent_keys[j]     = recent_keys[j + 1];
                recent_keys[j + 1] = temp;
            }
        }
    }
}

static char keycode_to_char(uint16_t keycode) {
    return pgm_read_byte(code_to_name + keycode - 4);
}

static bool is_semoi_key(uint16_t keycode, keyrecord_t *record) {
    if ((get_mods() | get_oneshot_mods()) != 0) return false;

    if (keycode >= QK_MODS && keycode <= QK_TAP_DANCE_MAX) {
        if (record->tap.count != 1) return false;
        keycode &= 0xFF;
    }

    switch (keycode) {
        case KC_A ... KC_Z:
            return true;
        case KC_DOT:
        case KC_SCLN:
            return true;
        default:
            return false;
    }
}

static bool update_recent_keys(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) return true;

    keycode = keycode & 0xFF;
    DEBUG_PRINT("semoi: update_recent_keys - keycode: %d(%c)\n", keycode, keycode_to_char(keycode));

    for (int i = 0; i < SEMOI_BUFFER_SIZE; i++) {
        if (recent_keys[i] == KC_NO) {
            recent_keys[i] = keycode;
            break;
        }
    }

    deadline = record->event.time + SEMOI_TIMEOUT_MS;
    return true;
}

static uint32_t check_and_type_semoi(uint32_t trigger_time, void *cb_arg) {
    uint16_t cycle_num = (uint16_t)(uintptr_t)cb_arg;

    sort_recent_keys();

    // --- 약어 입력 처리 ---
    {
#ifdef SEMOI_SHORTCUTS_ENABLE
        int recent_size = 0;
        while (recent_size < SEMOI_BUFFER_SIZE && recent_keys[recent_size] != KC_NO) {
            recent_size++;
        }

        const SemoiShortcut *target_shortcut       = NULL;
        int                  shortcut_search_start = semoi_shortcut_index[recent_size - 1];
        int                  shortcut_search_end   = semoi_shortcut_index[recent_size];

        for (int i = shortcut_search_start; i < shortcut_search_end; i++) {
            const SemoiShortcut *shortcut = &semoi_shortcut[i];
            bool                 is_match = true;

            for (int j = 0; j < recent_size; j++) {
                if (shortcut->shortcuts[j] != recent_keys[j]) {
                    is_match = false;
                    break;
                }
            }
            if (is_match) {
                target_shortcut = shortcut;
                break;
            }
        }

        if (target_shortcut != NULL) {
            DEBUG_PRINT("#9(semoi-shortcut)>");
            for (int i = 0; i < recent_size; i++) {
                DEBUG_PRINT("%c", keycode_to_char(recent_keys[i]));
            }
            DEBUG_PRINT(" ");

            bs_count = 0;

            int  last_chosung_index = -1, i = 0;
            bool no_duplicate_moum = false;

            for (i = 0; i < ARRAY_SIZE(target_shortcut->dubelsik); i++) {
                if (target_shortcut->dubelsik[i] == 0) break;

                SemoiType keycode_type = get_keycode_type_dubeolski(target_shortcut->dubelsik[i] & ~SHIFT_MASK);
                if (keycode_type == 0) {
                    bs_count++;
                    last_chosung_index = -1;
                } else if (keycode_type == DUBEOLSIK_JAUM) {
                    no_duplicate_moum = false;
                } else if (keycode_type == DUBEOLSIK_MOUM && !no_duplicate_moum) {
                    no_duplicate_moum  = true;
                    last_chosung_index = i;
                    bs_count++;
                }

                if (target_shortcut->dubelsik[i] & SHIFT_MASK) {
                    tap_code16(LSFT(target_shortcut->dubelsik[i] & ~SHIFT_MASK));
                    DEBUG_PRINT("%c", keycode_to_char(LSFT(target_shortcut->dubelsik[i] & ~SHIFT_MASK)));
                } else {
                    tap_code16(target_shortcut->dubelsik[i]);
                    DEBUG_PRINT("%c", keycode_to_char(target_shortcut->dubelsik[i]));
                }
            }

            if (last_chosung_index != -1) {
                bs_count += i - last_chosung_index;
            }

            DEBUG_PRINT("\n");
            clear_recent_keys();
            return 0;
        }
#endif
    };

    // --- 일반 입력 처리 ---
    {
        bool      is_processed = false;
        uint16_t  chosung = 0, jungsung = 0, jungsung2 = 0, jongseong = 0, jongseong2 = 0;
        SemoiType recent_types[SEMOI_BUFFER_SIZE];

        for (int i = 0; i < SEMOI_BUFFER_SIZE; i++) {
            recent_types[i] = get_keycode_type(recent_keys[i]);
        }

        for (int i = 0; i < ARRAY_SIZE(semoi_keymap); i++) {
            const SemoiLayout *target       = &semoi_keymap[i];
            int                match_count  = 0;
            bool               is_match_all = true;

            for (int j = 0; j < SEMOI_BUFFER_SIZE && recent_keys[j] != KC_NO; j++) {
                if (recent_types[j] != target->type) continue; // 초성/중성/종성 일치하는 타입만 확인

                if (recent_keys[j] == target->from[0] || recent_keys[j] == target->from[1] || recent_keys[j] == target->from[2]) {
                    match_count++;
                } else {
                    is_match_all = false;
                    break;
                }
            }

            const int required_match_count = (target->from[2] != 0 ? 3 : (target->from[1] != 0 ? 2 : 1));
            if (is_match_all && match_count == required_match_count) {
                DEBUG_PRINT("semoi(%d): match(index: %d) - %c %c %c\n", cycle_num, i, keycode_to_char(target->from[0]), keycode_to_char(target->from[1]), keycode_to_char(target->from[2]));

                is_processed = true;
                switch (target->type) {
                    case CHOSUNG_TYPE:
                        chosung = target->to[0];
                        break;
                    case JUNGSUNG_TYPE:
                        jungsung  = target->to[0];
                        jungsung2 = target->to[1];
                        break;
                    case JONGSEONG_TYPE:
                        jongseong  = target->to[0];
                        jongseong2 = target->to[1];
                        break;
                    default:
                        break;
                }
            }
        }

        if (!is_processed) return 0;

        DEBUG_PRINT("semoi(%d): chosung: %c, jungsung: %c, jongseong: %c\n", cycle_num, keycode_to_char(chosung), keycode_to_char(jungsung), keycode_to_char(jongseong));
        DEBUG_PRINT("#9(semoi-type)>");

#ifdef SEMOI_AUTO_IEUNG
        if (chosung == 0 && jungsung != 0 && last_key_type != CHOSUNG_TYPE) {
            chosung = KC_D;
        }
#endif

        uint16_t components[] = {chosung, jungsung, jungsung2, jongseong, jongseong2};
        for (int i = 0; i < 5; i++) {
            if (components[i] == 0) continue;
            bs_count = i == 0 ? 1 : bs_count + 1; // 초성 이후 백스페이스 카운트 증가
            DEBUG_PRINT("%c", keycode_to_char(components[i]));
            tap_code16(components[i]);
        }

        DEBUG_PRINT("\n");

        bool is_single_typing = (chosung != 0 && jungsung == 0 && jongseong == 0) || (chosung == 0 && jungsung != 0 && jongseong == 0) || (chosung == 0 && jungsung == 0 && jongseong != 0);
        if (is_single_typing) bs_count = 0;

        if (chosung != 0) last_key_type = CHOSUNG_TYPE;
        if (jungsung != 0) last_key_type = JUNGSUNG_TYPE;
        if (jongseong != 0) last_key_type = JONGSEONG_TYPE;

#ifdef SEMOI_ONEHAND_RIGHT_ENABLE
        // 한손 모드 단계 전환
        if (chosung != 0 && jungsung == 0 && jongseong == 0) {
            // 초성만 입력된 상태 → 중·종성 단계로 전환
            current_phase = ONEHAND_PHASE_JUNGSUNG_JONGSEONG;
        }
        if (jungsung != 0 || jongseong != 0) {
            // 중성/종성 입력이 끝나면 다음 글자를 위해 초성 단계로 복귀
            current_phase = ONEHAND_PHASE_CHOSUNG;
        }
#endif
        clear_recent_keys();
    };

    return 0;
}

#ifdef SEMOI_BACKSPACE_ENABLE
void process_backspace(void) {
    DEBUG_PRINT("semoi: process_backspace - %d\n", bs_count);

    if (bs_count == 0) {
        tap_code16(KC_BACKSPACE);
        return;
    }

    while (bs_count > 0) {
        tap_code16_delay(KC_BACKSPACE, bs_count * 5);
        bs_count--;
    }
}
#endif

void matrix_scan_semoi(void) {
    if (!is_recent_keys_empty() && timer_expired(timer_read(), deadline)) {
        deadline = 0;
        clear_recent_keys();
    }
}

// return true when semoi
bool process_record_semoi(uint16_t keycode, keyrecord_t *record) {
#ifdef SEMOI_ONEHAND_RIGHT_ENABLE
    // 중·종성 단계에서는 오른손 물리 글쇠를 왼손 키 코드로 변환
    if (current_phase == ONEHAND_PHASE_JUNGSUNG_JONGSEONG) {
        uint16_t converted = translate_onehand_right(keycode);
        if (converted != keycode) {
            keycode = converted;
        }
    }
#endif

#ifdef SEMOI_BACKSPACE_ENABLE
    if ((keycode & 0xFF) == KC_BACKSPACE && record->event.pressed && record->tap.count == 1) {
        process_backspace();
        return true;
    }
#endif

    if (!is_semoi_key(keycode, record)) {
        bs_count = 0;
        clear_recent_keys();
        return false;
    }

    update_recent_keys(keycode, record);

    uint16_t cycle_num = timer_read();

    DEBUG_PRINT("semoi(%d): key%s - keycode: %d\n", cycle_num, record->event.pressed ? "down" : "up", keycode);
    DEBUG_PRINT("semoi(%d): recent keys: ", cycle_num);
    for (int i = 0; i < SEMOI_BUFFER_SIZE; i++) {
        char value = keycode_to_char(recent_keys[i]);
        DEBUG_PRINT("%d(%c) ", recent_keys[i], value);
    }
    DEBUG_PRINT("\n");

    if (is_recent_keys_empty() || record->event.pressed) {
        return true;
    }

    defer_exec(SEMOI_DEFER_TIME, check_and_type_semoi, (void *)(uintptr_t)cycle_num);

    return true;
}

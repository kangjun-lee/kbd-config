/*
 * Semoi (세벌식 모아치기 e) chord engine, ported from qmk-semoi
 * (https://github.com/kangjun-lee/qmk-semoi).
 *
 * Chorded Sebeolsik keys are buffered and typed as Dubeolsik keystrokes, so the
 * host only needs its stock Dubeolsik IME. The engine is firmware-agnostic: it
 * works on HID keyboard usage IDs and emits through semoi_tap().
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

/* Set on a code passed to semoi_tap() when the key must be tapped with Left Shift. */
#define SEMOI_SHIFT 0x0200

/* Whether a usage ID takes part in Semoi chords (letters except P, '.', ';'). */
bool semoi_is_key(uint8_t usage);

/* Buffer a pressed chord key; keys beyond the 8-key buffer are dropped. */
void semoi_add_key(uint8_t usage);

bool semoi_has_pending(void);

/* Drop the buffered chord without typing it. */
void semoi_clear(void);

/*
 * Type the buffered chord as a word shortcut (when enabled) or as one syllable,
 * then clear the buffer. complete_compose taps Right after an initial+vowel
 * syllable so the host IME cannot split it.
 */
void semoi_commit(bool complete_compose);

/* Delete the last typed syllable/shortcut with Backspace taps, or tap Backspace once. */
void semoi_backspace(void);

/* Forget the last typed syllable; call when any other key is pressed. */
void semoi_reset_backspace(void);

/* Supplied by the integration: tap one HID usage ID, optionally with SEMOI_SHIFT. */
void semoi_tap(uint16_t code);

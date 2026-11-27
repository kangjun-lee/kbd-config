# TOTEM

A 38-key column-staggered split keyboard by GEIST, with custom keymap ported from Keyball39.

## Features

- Semoi Korean input method
- Home row mods (GACS)
- Combos for language switching
- Leader key sequences
- Multiple layers (Base, Semoi, Colemak, Function, Navigation, etc.)

## Hardware

- MCU: Seeed XIAO RP2040
- Keys: 38 (34 main + 2 outer pinky + 2 extra)
- Split: Yes (full-duplex serial)

## Build

```bash
make totem
```

## Flash

First time (set handedness):
```bash
# Left half
qmk flash -kb kangjun/totem -km default -bl uf2-split-left

# Right half
qmk flash -kb kangjun/totem -km default -bl uf2-split-right
```

Subsequent flashes:
```bash
make flash-totem
```

## Layout

```
L30 | Q    W    E    R    T  |    |  Y    U    I    O    P  | R34
    | A    S    D    F    G  |    |  H    J    K    L    ;  |
    | Z    X    C    V    B  |    |  N    M    ,    .    /  |
    |         ESC  SPC  TAB  |    | ENT  BSPC  xxx         |
```

## Layers

| Layer | Description |
|-------|-------------|
| BASE | QWERTY base layer |
| SEMOI | Korean input (Semoi) |
| COLEMAK | Colemak-DH with home row mods |
| FUNCTION | F-keys, media controls |
| NAVIGATION | Arrow keys, page up/down |
| WM | Window manager bindings (F13+key) |
| POINTER | Mouse keys |
| NUMERAL | Number pad |
| SYMBOLS | Symbols |
| CONFIG | Configuration layer |
| ONEHAND | Left-hand-only Semoi overlay (highest priority) |

## Left-hand Korean mode

- Enter with the physical Q key on NAVIGATION (hold the left Space/Nav thumb key, then press Q).
- Starts in the initial-consonant stage. Release all chord keys to emit the chord and automatically alternate between initials and vowels/finals.
- In the vowels/finals stage, chord the vowel and optional final consonant together; releasing all keys returns to initials.
- Tap the outer left key to switch stages manually while no chord keys are held.
- Exit by holding physical Q+W+E+R together. The exit chord emits nothing and restores the previous language and underlying layers.
- Uses the existing Korean input-source shortcut on entry. Configure the host input source as for normal Semoi.
- The left Space thumb key sends ordinary Space without changing stages; the left Tab thumb key sends ordinary Backspace and returns to initials on press. Both support host key repeat. Any pending chord is emitted first.
- With no chord keys held, 1 second without key activity returns to initials. Adjust `ONEHAND_IDLE_TIMEOUT_MS` in the default keymap's `config.h` to change this interval.

Initials mirror the existing right-hand layout onto the left hand:

```text
Physical:   Q   W   E   R   T
Initial:    -   ㅂ  ㄷ  ㄴ  ㅁ
Physical:   A   S   D   F   G
Initial:    -   ㅈ  ㄱ  ㅇ  ㅎ
Physical:   Z   X   C   V   B
Initial:    -   -   -   ㄹ  ㅅ
```

Existing initial-consonant chords are mirrored too (for example, physical F+D produces ㄲ).
Vowels/finals retain the existing left-hand Semoi layout; the leftmost thumb key adds the right-hand semicolon key's final ㅆ and its final-consonant chords.
For example, `G → F+S → D → B+X` enters 한국, releasing each chord before the next.
This overlay disables right-hand keys, home-row modifiers, language-switch combos, and word shortcuts. Normal layers retain their existing behavior outside the overlay, except for the new NAVIGATION entry key.

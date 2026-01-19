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

<p align="center">
  <img src="assets/banner.png" alt="kbd-firmware banner" width="100%">
</p>

<p align="center">
  QMK and ZMK firmware for my split keyboards,<br>
  with Miryoku-based keymaps for Colemak and Korean Sebeolsik.
</p>

## Keyboards

| Keyboard | Description | MCU |
|----------|-------------|-----|
| [`qmk/keyball39`](qmk/keyboards/keyball39) | Keyball39 with PMW3360 trackball | RP2040 |
| [`qmk/corne_ulp`](qmk/keyboards/corne_ulp) | Corne ULP (Ultra Low Power) | - |
| [`qmk/totem`](qmk/keyboards/totem) | TOTEM 38-key split (QMK) | RP2040 |
| [`zmk/totem`](zmk/keyboards/totem) | TOTEM 38-key split, wireless (ZMK) | nRF52840 (XIAO BLE) |

## Structure

```
kbd-firmware/
├── qmk_firmware/          # QMK as submodule
├── qmk/
│   ├── keyboards/         # Symlinked as qmk_firmware/keyboards/kangjun at build time
│   │   ├── keyball39/     # Keyball39 keyboard (lib/: keyball core, Semoi)
│   │   ├── corne_ulp/     # Corne ULP keyboard
│   │   ├── totem/         # TOTEM (QMK) (lib/: shared keycodes, Semoi)
│   │   ├── gpiotest/      # RP2040 pin diagnostics
│   │   └── rules.mk       # Adds qmk/lib and qmk/drivers to every build's include path
│   ├── lib/               # Shared across keyboards (oledkit, logofont, semoi shortcuts)
│   └── drivers/           # Custom drivers (pmw3360)
├── zmk/
│   ├── keyboards/
│   │   └── totem/         # ZMK_CONFIG: totem keymap/conf + boards/shields/totem
│   ├── lib/
│   │   └── semoi/         # ZMK module: Semoi (세모이) behavior
│   └── tools/             # totembat: read TOTEM battery level on macOS
├── build/                 # Build output (gitignored)
├── mise.toml              # Build/flash tasks (`mise tasks` to list)
└── .gitignore
```

## Prerequisites

- [mise](https://mise.jdx.dev/) (task runner)
- [QMK CLI](https://docs.qmk.fm/#/newbs_getting_started) installed
- ARM toolchain (`arm-none-eabi-gcc`)
- Docker (ZMK builds only)

## Setup

```bash
# Clone with submodules
git clone --recursive https://github.com/kangjun-lee/kbd-config.git
cd kbd-config

# Or if already cloned, init submodules
mise trust
mise run init
```

## Build

```bash
# QMK: keyball39 (default) | corne_ulp | totem | gpiotest
mise run build-qmk
mise run build-qmk corne_ulp
mise run build-all

# ZMK (Docker): totem (default) | settings_reset
mise run build-zmk                  # both halves
mise run build-zmk totem left       # one half only
```

Output goes to `build/`: `kangjun_keyball39_default.uf2`, `totem_zmk_left.uf2`, `totem_zmk_right.uf2`, ...

## Flash

```bash
# QMK
mise run flash-qmk keyball39
mise run flash-qmk totem left       # TOTEM: sets EEPROM handedness per half
mise run flash-qmk totem right

# ZMK: builds, then waits for /Volumes/XIAO-SENSE (double-tap reset on that XIAO)
mise run flash-zmk totem left
mise run flash-zmk totem right
mise run flash-zmk settings_reset   # erase Bluetooth bonds, then reflash that half
```

## References

- [Separate keymap repo for QMK](https://medium.com/@patrick.elmquist/separate-keymap-repo-for-qmk-136ff5a419bd) - Original blog post
- [QMK Firmware](https://github.com/qmk/qmk_firmware)
- [QMK Documentation](https://docs.qmk.fm/)

## License

Keyboard configurations are provided as-is. See individual keyboard folders for specific licenses.

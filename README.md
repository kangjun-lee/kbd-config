# kbd-firmware

Personal QMK keyboard firmware configurations using symlink-based build approach.

## Keyboards

| Keyboard | Description | MCU |
|----------|-------------|-----|
| `kangjun/keyball39` | Keyball39 with PMW3360 trackball | RP2040 |
| `kangjun/corne_ulp` | Corne ULP (Ultra Low Power) | - |
| `corne` | Custom Corne variant (rev1, rev4) | - |

## Structure

```
kbd-firmware/
├── qmk_firmware/          # QMK as submodule
├── keyboards/
│   ├── kangjun/
│   │   ├── keyball39/     # Keyball39 keyboard
│   │   ├── corne_ulp/     # Corne ULP keyboard
│   │   ├── lib/           # Shared libraries (keyball, oledkit, logofont)
│   │   └── drivers/       # Custom drivers (pmw3360)
│   └── corne/             # Custom Corne variant
├── build/                 # Build output (gitignored)
├── Makefile
└── .gitignore
```

## Prerequisites

- [QMK CLI](https://docs.qmk.fm/#/newbs_getting_started) installed
- ARM toolchain (`arm-none-eabi-gcc`)

## Setup

```bash
# Clone with submodules
git clone --recursive https://github.com/kangjun-lee/kbd-firmware.git
cd kbd-firmware

# Or if already cloned, init submodules
make init
```

## Build

```bash
# Build Keyball39
make keyball39

# Build Corne ULP
make corne_ulp

# Build Corne rev1
make corne

# Build all keyboards
make build-all
```

Output files are in `build/` directory (e.g., `kangjun_keyball39_default.uf2`).

## Flash

```bash
# Flash Keyball39
make flash-keyball39

# Flash Corne ULP
make flash-corne_ulp
```

## How It Works

This repo uses a **symlink-based approach** instead of QMK's External Userspace:

1. `make` creates symlinks: `keyboards/*` → `qmk_firmware/keyboards/*`
2. Runs QMK build inside `qmk_firmware/`
3. Cleans up symlinks after build

This allows full custom keyboard definitions (not just keymaps) to live outside the main QMK repo.

## Updating QMK

```bash
cd qmk_firmware
git fetch origin
git checkout <tag-or-commit>
cd ..
git add qmk_firmware
git commit -m "Update QMK firmware to <version>"
```

## References

- [Separate keymap repo for QMK](https://medium.com/@patrick.elmquist/separate-keymap-repo-for-qmk-136ff5a419bd) - Original blog post
- [QMK Firmware](https://github.com/qmk/qmk_firmware)
- [QMK Documentation](https://docs.qmk.fm/)

## License

Keyboard configurations are provided as-is. See individual keyboard folders for specific licenses.

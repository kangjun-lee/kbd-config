# kbd-firmware

Personal QMK keyboard firmware configurations using symlink-based build approach, plus a ZMK build of TOTEM.

## Keyboards

| Keyboard | Description | MCU |
|----------|-------------|-----|
| `kangjun/keyball39` | Keyball39 with PMW3360 trackball | RP2040 |
| `kangjun/corne_ulp` | Corne ULP (Ultra Low Power) | - |
| `corne` | Custom Corne variant (rev1, rev4) | - |
| `kangjun/totem` | TOTEM 38-key split (QMK) | RP2040 |
| `zmk/config` (totem) | TOTEM 38-key split, wireless (ZMK) | nRF52840 (XIAO BLE) |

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
├── zmk/
│   ├── config/            # ZMK config: totem keymap/conf + boards/shields/totem
│   ├── zmk-semoi/         # ZMK module: Semoi (세모이) behavior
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
git clone --recursive https://github.com/kangjun-lee/kbd-firmware.git
cd kbd-firmware

# Or if already cloned, init submodules
mise trust
mise run init
```

## Build

```bash
# Build Keyball39 (default)
mise run build

# Build another keyboard: keyball39 | corne_ulp | corne | totem | gpiotest
mise run build corne_ulp

# Build Keyball39 and Corne ULP
mise run build-all
```

Output files are in `build/` directory (e.g., `kangjun_keyball39_default.uf2`).

## Flash

```bash
# Flash: keyball39 | corne_ulp | totem | gpiotest
mise run flash keyball39

# TOTEM (QMK): set EEPROM handedness per half
mise run flash totem left
mise run flash totem right
```

## How It Works

This repo uses a **symlink-based approach** instead of QMK's External Userspace:

1. `mise run build` creates symlinks: `keyboards/*` → `qmk_firmware/keyboards/*`
2. Runs QMK build inside `qmk_firmware/`
3. Removes the symlinks after the build, also when it fails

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

## ZMK: TOTEM (XIAO BLE)

`zmk/config/totem.keymap` ports the QMK totem keymap (`keyboards/kangjun/totem`) to ZMK `v0.3`.
Builds run in Docker (`zmkfirmware/zmk-build-arm:3.5`); the west workspace lives in the Docker volume `zmk-v0.3-ws`.

```bash
mise run totem-zmk                  # build/totem_zmk_left.uf2, build/totem_zmk_right.uf2
mise run totem-zmk left             # one half only
mise run flash-totem-zmk left       # double-tap reset on the left XIAO, waits for /Volumes/XIAO-SENSE
mise run flash-totem-zmk right
mise run flash-zmk-settings-reset   # erase Bluetooth bonds on one XIAO (then reflash its half)
```

The left half is the central (connect it over USB or pair it over Bluetooth).
Bluetooth profiles, output selection and bootloader keys are on the CONFIG layer:
in Semoi/Colemak, hold the left outer key (FUNCTION), then hold the right outer key.

### Battery level (`mise run totembat`)

macOS does not show the battery of non-Apple BLE keyboards. `zmk/tools/totembat.swift` reads the
Battery Level characteristic over CoreBluetooth; `mise run totembat` installs it to `~/.local/bin/totembat`.

```bash
totembat          # TOTEM: 82%
```

Only the left (central) level is reported unless `totem.conf` enables
`CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING` and `CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_PROXY`.
The terminal app needs Bluetooth permission (System Settings → Privacy & Security → Bluetooth).

### Semoi behavior (`zmk/zmk-semoi`)

A Zephyr module that ports [qmk-semoi](https://github.com/kangjun-lee/qmk-semoi): Semoi chords are typed as
Dubeolsik keystrokes, so the host keeps its stock Dubeolsik IME.

```dts
#include <behaviors/semoi.dtsi>

&sm { defer-ms = <70>; };      // qmk-semoi SEMOI_DEFER_TIME (default 30)

&sm K                          // chord key
&lt_sm NUMERAL BSPC            // hold-tap with &sm tap: Backspace deletes the last syllable
```

| Setting | Default | qmk-semoi |
|---------|---------|-----------|
| `defer-ms` | 30 | `SEMOI_DEFER_TIME` |
| `timeout-ms` | 300 | `SEMOI_TIMEOUT_MS` |
| `complete-compose` | off | `SEMOI_COMPLETE_COMPOSE` |
| `CONFIG_ZMK_BEHAVIOR_SEMOI_SHORTCUTS` | n | `SEMOI_SHORTCUTS_ENABLE` |

Differences from QMK:
- A key pressed during the chord window commits the pending chord first instead of dropping it; a chord that matches nothing is discarded at once instead of lingering until the timeout.
- WM layer thumb keys fall through to their base bindings (QMK sent F13+key for their taps).
- CONFIG layer is reachable and holds Bluetooth/output keys.
- Not ported: the RP2040 RGB layer indicator and the uncommitted left-hand (ONEHAND) mode. Select word is a macro (Option+Right/Left, then hold Shift+Option+Right), not getreuer's stateful version.

## References

- [Separate keymap repo for QMK](https://medium.com/@patrick.elmquist/separate-keymap-repo-for-qmk-136ff5a419bd) - Original blog post
- [QMK Firmware](https://github.com/qmk/qmk_firmware)
- [QMK Documentation](https://docs.qmk.fm/)

## License

Keyboard configurations are provided as-is. See individual keyboard folders for specific licenses.

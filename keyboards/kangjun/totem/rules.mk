# Build Options
BOOTMAGIC_ENABLE = yes
EXTRAKEY_ENABLE = yes
CONSOLE_ENABLE = yes
COMMAND_ENABLE = no
NKRO_ENABLE = no
BACKLIGHT_ENABLE = no
AUDIO_ENABLE = no

# Split keyboard
SERIAL_DRIVER = vendor

# Features
COMBO_ENABLE = yes
LEADER_ENABLE = no
DEFERRED_EXEC_ENABLE = yes
WPM_ENABLE = no

# Disable unused features to save space
SPACE_CADET_ENABLE = no
MAGIC_ENABLE = no
MOUSEKEY_ENABLE = yes
RGBLIGHT_ENABLE = yes
WS2812_DRIVER = vendor
RGB_MATRIX_ENABLE = no
OLED_ENABLE = no

# Include totem common library
VPATH += keyboards/kangjun/lib
SRC += keyboards/kangjun/lib/totem/totem_common.c
SRC += keyboards/kangjun/lib/totem/semoi.c

# This file intentionally left blank
OS_DETECTION_ENABLE = no
VIA_ENABLE = no

BOOTMAGIC_ENABLE = no       # Enable Bootmagic Lite
EXTRAKEY_ENABLE = yes        # Audio control and System control
CONSOLE_ENABLE= yes         # Console for debug
COMMAND_ENABLE = no         # Commands for debug and configuration
NKRO_ENABLE = no            # Enable N-Key Rollover
BACKLIGHT_ENABLE = no       # Enable keyboard backlight functionality
AUDIO_ENABLE = no           # Audio output
WPM_ENABLE = yes
COMBO_ENABLE = no
DEFERRED_EXEC_ENABLE = yes
MOUSEKEY_ENABLE = yes

SRC += keymaps/default/semoi.c

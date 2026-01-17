RGBLIGHT_ENABLE = no
OLED_ENABLE = yes
VIA_ENABLE = no
SEND_STRING_ENABLE = yes

CONSOLE_ENABLE= yes

SRC += features/select_word.c

SRC += lib/oledkit/oledkit.c    # OLED utility for Keyball series.

# Include common library
SRC += lib/keyball/keyball.c
SRC += lib/keyball/semoi.c

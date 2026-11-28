RGBLIGHT_ENABLE = no
OLED_ENABLE = yes
VIA_ENABLE = no
SEND_STRING_ENABLE = yes

CONSOLE_ENABLE= yes

SRC += features/select_word.c

SRC += oledkit/oledkit.c    # OLED utility for Keyball series (qmk/lib).

# Include common library
SRC += lib/keyball.c
SRC += lib/semoi.c

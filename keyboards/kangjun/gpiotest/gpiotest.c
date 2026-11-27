// Every pin in GPIOTEST_PINS is driven HIGH (3.3V) and LOW (0V) together,
// alternating every GPIOTEST_PHASE_MS. All pins share one level at any time,
// so no current flows through the keyboard's diode matrix even if keys are pressed.
// A pin that stays fixed on the multimeter while others toggle is dead or shorted.

#include "quantum.h"

static const pin_t test_pins[] = GPIOTEST_PINS;

static bool     level;
static uint32_t last_toggle;

static void write_all(bool high) {
    for (uint8_t i = 0; i < ARRAY_SIZE(test_pins); i++) {
        gpio_write_pin(test_pins[i], high);
    }
}

void keyboard_post_init_kb(void) {
    for (uint8_t i = 0; i < ARRAY_SIZE(test_pins); i++) {
        gpio_set_pin_output(test_pins[i]);
    }
    level = true;
    write_all(level);
    last_toggle = timer_read32();
    keyboard_post_init_user();
}

void housekeeping_task_kb(void) {
    if (timer_elapsed32(last_toggle) >= GPIOTEST_PHASE_MS) {
        last_toggle = timer_read32();
        level       = !level;
        write_all(level);
    }
}

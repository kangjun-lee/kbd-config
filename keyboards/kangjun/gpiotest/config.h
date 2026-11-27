#pragma once

// Pro Micro footprint GPIOs on RP2040 boards. Remove pins here to leave them untouched.
#ifndef GPIOTEST_PINS
#    define GPIOTEST_PINS \
        { GP0, GP1, GP2, GP3, GP4, GP5, GP6, GP7, GP8, GP9, GP20, GP21, GP22, GP23, GP26, GP27, GP28, GP29 }
#endif

// Duration of each HIGH / LOW phase.
#ifndef GPIOTEST_PHASE_MS
#    define GPIOTEST_PHASE_MS 3000
#endif

// Copyright 2022 GEIST @geigeigeist
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "quantum.h"

// clang-format off

/*
 * TOTEM Layout Macro (38 keys)
 *
 * Physical layout:
 *
 * L30 | L00  L01  L02  L03  L04 |    | R04  R03  R02  R01  R00 | R34
 *     | L10  L11  L12  L13  L14 |    | R14  R13  R12  R11  R10 |
 *     | L20  L21  L22  L23  L24 |    | R24  R23  R22  R21  R20 |
 *     |           L32  L33  L34 |    | R30  R31  R32           |
 *
 * Matrix positions:
 * - Left side:  rows 0-3, cols 0-4
 * - Right side: rows 4-7, cols 0-4
 */

#define LAYOUT( \
         L00, L01, L02, L03, L04,      R04, R03, R02, R01, R00,          \
         L10, L11, L12, L13, L14,      R14, R13, R12, R11, R10,          \
    L30, L20, L21, L22, L23, L24,      R24, R23, R22, R21, R20, R34,     \
                   L32, L33, L34,      R30, R31, R32                      \
    ) \
    { \
        { L00,   L01,   L02,   L03,   L04   }, \
        { L10,   L11,   L12,   L13,   L14   }, \
        { L20,   L21,   L22,   L23,   L24   }, \
        { L30,   KC_NO, L32,   L33,   L34   }, \
        { R00,   R01,   R02,   R03,   R04   }, \
        { R10,   R11,   R12,   R13,   R14   }, \
        { R20,   R21,   R22,   R23,   R24   }, \
        { R34,   KC_NO, R32,   R31,   R30   }, \
    }

// clang-format on

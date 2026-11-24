// SPDX-License-Identifier: GPL-2.0
// Copyright (C) 2020 Martin Whitaker.

#include <stdint.h>

// Implement the 64-bit division primitive. This is only needed for 32-bit
// builds. Use exact integer shift-subtract division instead of the x87
// floating-point approximation, so that no FPU is needed.

uint64_t __udivdi3(uint64_t num, uint64_t den)
{
    uint64_t quot = 0, rem = 0;
    if (den == 0) return 0;
    for (int i = 63; i >= 0; i--) {
        rem = (rem << 1) | ((num >> i) & 1);
        if (rem >= den) {
            rem -= den;
            quot |= (uint64_t)1 << i;
        }
    }
    return quot;
}

// SPDX-License-Identifier: GPL-2.0
// Copyright (C) 2020 Martin Whitaker.

#include <stdint.h>

// Implement the 64-bit division primitive. This is only needed for 32-bit
// builds. Use exact integer shift-and-subtract division, so the result is
// exact for all 64-bit operands and no FPU is needed.

uint64_t __udivdi3(uint64_t num, uint64_t den)
{
    uint64_t quot = 0, rem = 0;
    if (den == 0) return 0;
    for (int i = 63; i >= 0; i--) {
        uint64_t carry = rem >> 63;
        rem = (rem << 1) | ((num >> i) & 1);
        if (carry || rem >= den) {
            rem -= den;
            quot |= (uint64_t)1 << i;
        }
    }
    return quot;
}

// SPDX-License-Identifier: GPL-2.0

#include <stdint.h>
#include <stdio.h>

#include "div64.h"

typedef struct {
    uint64_t num;
    uint64_t den;
    uint64_t quo;
} vector_t;

static const vector_t vectors[] = {
    { 10, 3, 3 },
    { 7, 0, 0 },
    { 0, 5, 0 },
    { 1ULL << 53, (1ULL << 53) + 1, 0 },
    { (1ULL << 53) + 1, 1, (1ULL << 53) + 1 },
    { UINT64_MAX, 3, 0x5555555555555555ULL },
    { UINT64_MAX, UINT64_MAX, 1 },
    { UINT64_MAX, 1, UINT64_MAX },
    { UINT64_MAX - 1, UINT64_MAX, 0 },
    { 0x8000000000000001ULL, 2, 0x4000000000000000ULL },
};

int main(void)
{
    int failures = 0;

    for (unsigned i = 0; i < sizeof(vectors) / sizeof(vectors[0]); i++) {
        uint64_t got = __udivdi3(vectors[i].num, vectors[i].den);
        if (got != vectors[i].quo) {
            printf("FAIL: %llu / %llu = %llu, expected %llu\n",
                   (unsigned long long)vectors[i].num, (unsigned long long)vectors[i].den,
                   (unsigned long long)got, (unsigned long long)vectors[i].quo);
            failures++;
        }
    }
    if (failures == 0) {
        printf("div64: all tests passed\n");
    }
    return failures != 0;
}

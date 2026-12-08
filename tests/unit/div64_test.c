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

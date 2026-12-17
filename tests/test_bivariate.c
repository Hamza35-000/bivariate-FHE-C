#include <assert.h>
#include <stdio.h>
#include "bivariate.h"

#define N 4u

int main(void)
{
    const uint64_t p[N] = {
        0,
        UINT64_C(0x1FFFF),
        UINT64_MAX,
        UINT64_C(1) << 63
    };

    int32_t limbs[LIMB_COUNT * N];
    uint64_t result[N];

    const int32_t expected[LIMB_COUNT * N] = {
         0,  0,  0, -32768,
         0,  0,  0,      0,
         0,  2,  0,      0,
         0, -1, -1,      0
    };

    bivariate_decompose(p, N, limbs);

    for (size_t i = 0; i < LIMB_COUNT * N; ++i)
    {
        assert(limbs[i] == expected[i]);
    }

    bivariate_compose(limbs, N, result);

    for (size_t i = 0; i < N; ++i)
    {
        assert(result[i] == p[i]);
    }

    puts("Bivariate representation tests passed.");

    return 0;
}
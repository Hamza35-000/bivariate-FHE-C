#include <assert.h>
#include <stdio.h>
#include "decomposition.h"

static void check(uint64_t a)
{
    int32_t d[LIMB_COUNT];

    decompose_u64(a, d);

    for (unsigned i = 0; i < LIMB_COUNT; ++i)
    {
        assert(d[i] >= -32768 &&
               d[i] <= 32767);
    }

    assert(compose_u64(d) == a);
}

int main(void)
{
    check(0);
    check(1);
    check(UINT64_MAX);
    check(UINT64_C(1) << 63);

    for (uint64_t a = 0; a < 65536; ++a)
    {
        check(a);
    }

    int32_t d[LIMB_COUNT];

    decompose_u64(UINT64_C(0x1FFFF), d);

    assert(d[0] == 0 && d[1] == 0 &&
           d[2] == 2 && d[3] == -1);

    puts("All decomposition tests passed.");

    return 0;
}
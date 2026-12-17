#include "decomposition.h"

#define BASE (UINT64_C(1) << LIMB_BITS)
#define MASK (BASE - 1)

void decompose_u64(
    uint64_t a,
    int32_t digits[LIMB_COUNT]
)
{
    for (unsigned i = LIMB_COUNT; i > 0; --i)
    {
        uint64_t r = a & MASK;

        a >>= LIMB_BITS;

        if (r >= BASE / 2)
        {
            digits[i - 1] = (int32_t)r
                          - (int32_t)BASE;
            ++a;
        }
        else
        {
            digits[i - 1] = (int32_t)r;
        }
    }
}

uint64_t compose_u64(
    const int32_t digits[LIMB_COUNT]
)
{
    uint64_t a = 0;

    for (unsigned i = 0; i < LIMB_COUNT; ++i)
    {
        a = (a << LIMB_BITS)
          + (uint64_t)digits[i];
    }

    return a;
}
#include "normalization.h"

#define BASE (INT64_C(1) << LIMB_BITS)
#define HALF_BASE (BASE / 2)

void bivariate_normalize(
    int32_t *limbs,
    size_t n
)
{
    for (size_t i = 0; i < n; ++i)
    {
        int64_t carry = 0;

        for (size_t j = LIMB_COUNT; j > 0; --j)
        {
            size_t index = (j - 1) * n + i;

            int64_t value =
                (int64_t)limbs[index] + carry;

            int64_t r = value % BASE;

            if (r >= HALF_BASE)
                r -= BASE;
            else if (r < -HALF_BASE)
                r += BASE;

            limbs[index] = (int32_t)r;

            carry = (value - r) / BASE;
        }

        /* Final carry discarded mod 2^64. */
    }
}
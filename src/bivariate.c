#include "bivariate.h"

void bivariate_decompose(
    const uint64_t *coeffs,
    size_t n,
    int32_t *limbs
)
{
    int32_t digits[LIMB_COUNT];

    for (size_t i = 0; i < n; ++i)
    {
        decompose_u64(coeffs[i], digits);

        for (size_t j = 0; j < LIMB_COUNT; ++j)
        {
            limbs[j * n + i] = digits[j];
        }
    }
}

void bivariate_compose(
    const int32_t *limbs,
    size_t n,
    uint64_t *coeffs
)
{
    int32_t digits[LIMB_COUNT];

    for (size_t i = 0; i < n; ++i)
    {
        for (size_t j = 0; j < LIMB_COUNT; ++j)
        {
            digits[j] = limbs[j * n + i];
        }

        coeffs[i] = compose_u64(digits);
    }
}
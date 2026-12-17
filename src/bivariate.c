#include "bivariate.h"
#include "normalization.h"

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

void bivariate_add_lazy(
    const int32_t *a,
    const int32_t *b,
    size_t n,
    int32_t *out
)
{
    for (size_t i = 0; i < LIMB_COUNT * n; ++i)
    {
        out[i] = a[i] + b[i];
    }
}

void bivariate_add(
    const int32_t *a,
    const int32_t *b,
    size_t n,
    int32_t *out
)
{
    bivariate_add_lazy(a, b, n, out);

    bivariate_normalize(out, n);
}
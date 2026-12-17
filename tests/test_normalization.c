#include <assert.h>
#include <stdio.h>
#include "bivariate.h"
#include "normalization.h"

#define N 4u

static void check_centered(
    const int32_t *limbs,
    size_t n
)
{
    for (size_t i = 0; i < LIMB_COUNT * n; ++i)
    {
        assert(limbs[i] >= -32768 &&
               limbs[i] <= 32767);
    }
}

static void check_add(
    const uint64_t *a,
    const uint64_t *b
)
{
    int32_t al[LIMB_COUNT * N];
    int32_t bl[LIMB_COUNT * N];
    int32_t out[LIMB_COUNT * N];

    uint64_t result[N];

    bivariate_decompose(a, N, al);
    bivariate_decompose(b, N, bl);

    /* Test lazy addition. */

    bivariate_add_lazy(al, bl, N, out);

    for (size_t i = 0; i < LIMB_COUNT * N; ++i)
    {
        assert(out[i] == al[i] + bl[i]);
    }

    bivariate_compose(out, N, result);

    for (size_t i = 0; i < N; ++i)
    {
        assert(result[i] == a[i] + b[i]);
    }

    /* Test normalization. */

    bivariate_normalize(out, N);

    check_centered(out, N);

    bivariate_compose(out, N, result);

    for (size_t i = 0; i < N; ++i)
    {
        assert(result[i] == a[i] + b[i]);
    }

    /* Test in-place addition. */

    bivariate_add(al, bl, N, al);

    check_centered(al, N);

    for (size_t i = 0; i < LIMB_COUNT * N; ++i)
    {
        assert(al[i] == out[i]);
    }
}

/* Deterministic test generator.
 * Not cryptographic randomness.
 */

static uint64_t next_u64(void)
{
    static uint64_t state =
        UINT64_C(0x123456789abcdef);

    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;

    return state;
}

int main(void)
{
    /* Positive and negative carries. */

    int32_t positive[4] = {0, 0, 0, 60000};
    int32_t negative[4] = {0, 0, 0, -60000};

    bivariate_normalize(positive, 1);
    bivariate_normalize(negative, 1);

    assert(positive[2] == 1 &&
           positive[3] == -5536);

    assert(negative[2] == -1 &&
           negative[3] == 5536);

    /* Extreme signed values. */

    int32_t wide[4] = {
        INT32_MIN,
        INT32_MAX,
        INT32_MIN,
        INT32_MAX
    };

    uint64_t before = compose_u64(wide);

    bivariate_normalize(wide, 1);

    check_centered(wide, 1);

    assert(compose_u64(wide) == before);

    /* Addition edge cases. */

    uint64_t a[N] = {
        30000,
        UINT64_MAX - 29999,
        UINT64_MAX,
        UINT64_C(0x7fff7fff7fff7fff)
    };

    uint64_t b[N] = {
        30000,
        UINT64_MAX - 29999,
        1,
        UINT64_C(0x0001000100010001)
    };

    check_add(a, b);

    /* Randomized tests. */

    for (size_t t = 0; t < 10000; ++t)
    {
        for (size_t i = 0; i < N; ++i)
        {
            a[i] = next_u64();
            b[i] = next_u64();
        }

        check_add(a, b);
    }

    puts("Addition and normalization tests passed.");

    return 0;
}
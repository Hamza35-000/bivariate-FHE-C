#include "bivariate.h"
#include "polynomial.h"

#include <assert.h>
#include <stdio.h>

#define MAX_N 1024
#define HALF_BASE (INT32_C(1) << (LIMB_BITS - 1))

/* Deterministic generator for test inputs. */
static uint64_t random_u64(void)
{
    static uint64_t state = UINT64_C(123456789);

    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;

    return state;
}

static void check_product(
    const uint64_t *a,
    const uint64_t *b,
    size_t n
)
{
    uint64_t expected[MAX_N];
    uint64_t actual[MAX_N];

    int32_t al[LIMB_COUNT * MAX_N];
    int32_t bl[LIMB_COUNT * MAX_N];
    int32_t cl[LIMB_COUNT * MAX_N];

    assert(n <= MAX_N);

    bivariate_decompose(a, n, al);
    bivariate_decompose(b, n, bl);

    assert(bivariate_mul_ntt(al, bl, n, cl));

    /* Check centered output coefficients. */
    for (size_t i = 0; i < LIMB_COUNT * n; ++i)
        assert(cl[i] >= -HALF_BASE && cl[i] < HALF_BASE);

    bivariate_compose(cl, n, actual);

    poly_mul_negacyclic_ref(a, b, n, expected);

    /* Compare with the reference multiplication. */
    for (size_t i = 0; i < n; ++i)
        assert(actual[i] == expected[i]);
}

static void test_random_products(void)
{
    uint64_t a[MAX_N];
    uint64_t b[MAX_N];

    for (size_t n = 1; n <= MAX_N; n <<= 1)
    {
        for (unsigned trial = 0; trial < 5; ++trial)
        {
            for (size_t i = 0; i < n; ++i)
            {
                a[i] = random_u64();
                b[i] = random_u64();
            }

            check_product(a, b, n);
        }
    }
}

static void test_boundary_products(void)
{
    uint64_t a[8] = {
        UINT64_MAX, 0, 1, 32768,
        UINT64_C(1) << 63, 65535, 32767, 1
    };

    uint64_t b[8] = {
        1, UINT64_MAX, 32768, 0,
        UINT64_C(1) << 63, 65536, 1, UINT64_MAX
    };

    check_product(a, b, 8);

    /* All limbs at their minimum centered value. */
    int32_t limbs[LIMB_COUNT * 8];

    for (size_t i = 0; i < LIMB_COUNT * 8; ++i)
        limbs[i] = -HALF_BASE;

    bivariate_compose(limbs, 8, a);

    check_product(a, a, 8);
}

static void test_wrap_and_alias(void)
{
    uint64_t a[4] = {0, 0, 0, 1};
    uint64_t b[4] = {0, 1, 0, 0};

    uint64_t out[4];

    int32_t al[LIMB_COUNT * 4];
    int32_t bl[LIMB_COUNT * 4];

    bivariate_decompose(a, 4, al);
    bivariate_decompose(b, 4, bl);

    assert(bivariate_mul_ntt(al, bl, 4, al));

    bivariate_compose(al, 4, out);

    assert(out[0] == UINT64_MAX);

    for (size_t i = 1; i < 4; ++i)
        assert(out[i] == 0);
}

static void test_invalid_inputs(void)
{
    int32_t a[LIMB_COUNT * 4] = {0};
    int32_t b[LIMB_COUNT * 4] = {0};
    int32_t out[LIMB_COUNT * 4] = {0};

    assert(!bivariate_mul_ntt(a, b, 0, out));
    assert(!bivariate_mul_ntt(a, b, 3, out));

    assert(!bivariate_mul_ntt(a, b, (size_t)1 << 21, out));
    assert(!bivariate_mul_ntt(NULL, b, 4, out));

    a[0] = HALF_BASE;

    assert(!bivariate_mul_ntt(a, b, 4, out));
}

int main(void)
{
    test_random_products();
    test_boundary_products();
    test_wrap_and_alias();
    test_invalid_inputs();

    puts("NTT based bivariate multiplication tests passed.");

    return 0;
}
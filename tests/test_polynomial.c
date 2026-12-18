#include <assert.h>
#include <stdio.h>
#include "polynomial.h"

static void check_product(
    const uint64_t *a,
    const uint64_t *b,
    const uint64_t *expected,
    size_t n
)
{
    uint64_t out[4];

    assert(n <= 4);

    poly_mul_negacyclic_ref(a, b, n, out);

    for (size_t i = 0; i < n; ++i)
    {
        assert(out[i] == expected[i]);
    }
}

int main(void)
{
    const uint64_t a[4] = {1, 2, 3, 4};
    const uint64_t x[4] = {0, 1, 0, 0};

    const uint64_t expected[4] = {
        (uint64_t)-4, 1, 2, 3
    };

    const uint64_t one[4] = {1, 0, 0, 0};
    const uint64_t zero[4] = {0, 0, 0, 0};

    check_product(a, x, expected, 4);
    check_product(a, one, a, 4);
    check_product(a, zero, zero, 4);

    const uint64_t b[2] = {1, 2};
    const uint64_t c[2] = {3, 4};
    const uint64_t bc[2] = {(uint64_t)-5, 10};

    check_product(b, c, bc, 2);

    const uint64_t large[1] = {UINT64_MAX};
    const uint64_t two[1] = {2};
    const uint64_t wrapped[1] = {UINT64_MAX - 1};

    check_product(large, two, wrapped, 1);

    puts("Polynomial multiplication tests passed.");

    return 0;
}
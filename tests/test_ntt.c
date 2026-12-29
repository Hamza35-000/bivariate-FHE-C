#include "ntt.h"
#include "modular.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_roots(size_t n, uint32_t q, uint32_t g)
{
    ntt_ctx ctx;

    assert(ntt_init(&ctx, n, q, g));

    assert(ctx.n == n);
    assert(ctx.q == q);

    assert(mod_pow(ctx.psi, n, q) == q - 1);
    assert(mod_pow(ctx.psi, 2 * n, q) == 1);

    assert(ctx.omega == mod_mul(ctx.psi, ctx.psi, q));
    assert(mod_pow(ctx.omega, n, q) == 1);

    if (n > 1)
        assert(mod_pow(ctx.omega, n / 2, q) == q - 1);

    assert(mod_mul(ctx.psi, ctx.psi_inv, q) == 1);
    assert(mod_mul(ctx.omega, ctx.omega_inv, q) == 1);
    assert(mod_mul((uint32_t)n, ctx.n_inv, q) == 1);
}

static void test_invalid_parameters(void)
{
    ntt_ctx ctx;

    assert(!ntt_init(&ctx, 0, 17, 3));
    assert(!ntt_init(&ctx, 5, 17, 3));
    assert(!ntt_init(&ctx, 16, 17, 3));
    assert(!ntt_init(&ctx, 4, 17, 1));
    assert(!ntt_init(&ctx, 4, 19, 2));
}

/* Direct polynomial evaluation using Horner's method. */
static uint32_t evaluate(
    const uint32_t *a,
    size_t n,
    uint32_t x,
    uint32_t q
)
{
    uint32_t value = 0;

    for (size_t i = n; i > 0; --i)
    {
        value = mod_add(
            mod_mul(value, x, q),
            a[i - 1],
            q
        );
    }

    return value;
}

static void test_transform(size_t n, uint32_t q)
{
    ntt_ctx ctx;
    uint32_t a[64], hat[64];

    assert(n <= 64);
    assert(ntt_init(&ctx, n, q, 3));

    for (size_t i = 0; i < n; ++i)
        a[i] = (uint32_t)((i * i + 3 * i + 1) % q);

    memcpy(hat, a, n * sizeof(*a));

    ntt_forward(&ctx, hat);

    /* Compare the NTT with direct polynomial evaluation. */
    for (size_t k = 0; k < n; ++k)
    {
        uint32_t root = mod_pow(ctx.psi, 2 * k + 1, q);

        assert(hat[k] == evaluate(a, n, root, q));
    }

    ntt_inverse(&ctx, hat);

    for (size_t i = 0; i < n; ++i)
        assert(hat[i] == a[i]);
}

static void test_product(void)
{
    ntt_ctx ctx;

    uint32_t a[8] = {0, 0, 0, 0, 0, 0, 0, 1};
    uint32_t b[8] = {0, 1, 0, 0, 0, 0, 0, 0};

    assert(ntt_init(&ctx, 8, 17, 3));

    ntt_forward(&ctx, a);
    ntt_forward(&ctx, b);

    for (size_t i = 0; i < 8; ++i)
        a[i] = mod_mul(a[i], b[i], ctx.q);

    ntt_inverse(&ctx, a);

    /* X^7 * X = -1 mod X^8 + 1. */
    assert(a[0] == 16);

    for (size_t i = 1; i < 8; ++i)
        assert(a[i] == 0);
}

int main(void)
{
    test_roots(4, 89, 3);
    test_roots(8, 353, 3);
/* Check roots with the primes used in bivariate multiplication. */
    test_roots(1024, 998244353, 3);
    test_roots(1024, 1004535809, 3);

    test_invalid_parameters();
/* Test small transforms with a simple prime modulus. */
    test_transform(1, 17);
    test_transform(4, 17);
    test_transform(8, 17);
/* Check transforms with both CRT primes. */
    test_transform(64, 998244353);
    test_transform(64, 1004535809);

    test_product();

    puts("Negacyclic NTT and INTT tests passed.");

    return 0;
}
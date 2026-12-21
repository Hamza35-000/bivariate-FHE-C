#include "ntt.h"
#include "modular.h"

#include <assert.h>
#include <stdio.h>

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

int main(void)
{
    test_roots(4, 17, 3);
    test_roots(8, 17, 3);

    test_roots(1024, 998244353, 3);
    test_roots(1024, 1004535809, 3);

    test_invalid_parameters();

    puts("NTT Initialization tests successful.");

    return 0;
}
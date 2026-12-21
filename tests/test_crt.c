#include "crt.h"
#include "modular.h"

#include <assert.h>
#include <stdio.h>

int main(void)
{
    crt2_ctx ctx;

    assert(!crt2_init(&ctx, 17, 17));
    assert(crt2_init(&ctx, 17, 97));

    assert(crt2_reconstruct(&ctx, 0, 0) == 0);
    assert(crt2_reconstruct(&ctx, 15, 3) == 100);
    assert(crt2_reconstruct_centered(&ctx, 14, 94) == -3);

    for (int64_t x = -824; x <= 824; ++x)
    {
        uint32_t r0 = mod_from_i64(x, ctx.q0);
        uint32_t r1 = mod_from_i64(x, ctx.q1);

        assert(crt2_reconstruct_centered(&ctx, r0, r1) == x);
    }

    assert(crt2_init(&ctx, 2, 17));
    assert(crt2_reconstruct_centered(&ctx, 1, 0) == -17);

    assert(crt2_init(&ctx, 998244353, 1004535809));

    int64_t x = -INT64_C(123456789012345);

    assert(crt2_reconstruct_centered(
        &ctx,
        mod_from_i64(x, ctx.q0),
        mod_from_i64(x, ctx.q1)
    ) == x);

    /* Large Q may exceed INT64_MAX but its centered residues do not */
    assert(crt2_init(
        &ctx,
        UINT32_C(4294967291),
        UINT32_C(4294967279)
    ));

    assert(crt2_reconstruct_centered(
        &ctx,
        ctx.q0 - 1,
        ctx.q1 - 1
    ) == -1);

    puts("CRT tests passed.");

    return 0;
}
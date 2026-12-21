#include "crt.h"
#include "modular.h"

bool crt2_init(
    crt2_ctx *ctx,
    uint32_t q0,
    uint32_t q1
)
{
    if (q0 < 2 || q1 < 2 || q0 == q1)
        return false;

    ctx->q0 = q0;
    ctx->q1 = q1;
    ctx->q0_inv = mod_inv_prime(q0 % q1, q1);
    ctx->modulus = (uint64_t)q0 * q1;

    return true;
}

uint64_t crt2_reconstruct(
    const crt2_ctx *ctx,
    uint32_t r0,
    uint32_t r1
)
{
    uint32_t delta = mod_sub(
        r1,
        r0 % ctx->q1,
        ctx->q1
    );

    uint32_t t = mod_mul(
        delta,
        ctx->q0_inv,
        ctx->q1
    );

    return (uint64_t)r0 + (uint64_t)ctx->q0 * t;
}

int64_t crt2_reconstruct_centered(
    const crt2_ctx *ctx,
    uint32_t r0,
    uint32_t r1
)
{
    uint64_t x = crt2_reconstruct(ctx, r0, r1);
    uint64_t q = ctx->modulus;

    /* Avoid an out of range conversion to int64_t. */
    if (x >= q - q / 2)
        return -(int64_t)(q - x);

    return (int64_t)x;
}
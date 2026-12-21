#include "ntt.h"
#include "modular.h"

bool ntt_init(
    ntt_ctx *ctx,
    size_t n,
    uint32_t q,
    uint32_t g
)
{
    if (q < 3 || g == 0 || g >= q || n == 0)
        return false;

    if ((n & (n - 1)) != 0 || n > (q - 1) / 2)
        return false;

    uint32_t order = 2 * (uint32_t)n;

    if ((q - 1) % order != 0)
        return false;

    uint32_t psi = mod_pow(g, (q - 1) / order, q);

    if (mod_pow(psi, n, q) != q - 1)
        return false;

    ctx->n = n;
    ctx->q = q;
    ctx->psi = psi;
    ctx->omega = mod_mul(psi, psi, q);

    ctx->psi_inv = mod_inv_prime(psi, q);
    ctx->omega_inv = mod_inv_prime(ctx->omega, q);
    ctx->n_inv = mod_inv_prime((uint32_t)n, q);

    return true;
}


/* TODO: Implement forward and inverse negacyclic NTT. */
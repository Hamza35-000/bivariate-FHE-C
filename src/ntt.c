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


static void bit_reverse(uint32_t *a, size_t n)
{
    size_t j = 0;

    for (size_t i = 1; i < n; ++i)
    {
        size_t bit = n >> 1;

        while (j & bit)
        {
            j ^= bit;
            bit >>= 1;
        }

        j ^= bit;

        if (i < j)
        {
            uint32_t tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
        }
    }
}



static void ntt_cyclic(
    uint32_t *a,
    size_t n,
    uint32_t root,
    uint32_t q
)
{
    bit_reverse(a, n);

    for (size_t len = 2; len <= n; len <<= 1)
    {
        size_t half = len / 2;

        uint32_t wlen = mod_pow(root, n / len, q);

        for (size_t i = 0; i < n; i += len)
        {
            uint32_t w = 1;

            for (size_t j = 0; j < half; ++j)
            {
                uint32_t u = a[i + j];

                uint32_t v = mod_mul(
                    a[i + j + half],
                    w,
                    q
                );

                a[i + j] = mod_add(u, v, q);

                a[i + j + half] = mod_sub(u, v, q);

                w = mod_mul(w, wlen, q);
            }
        }
    }
}


void ntt_forward(const ntt_ctx *ctx, uint32_t *a)
{
    uint32_t w = 1;

    /* Twist: evaluate at psi * omega^k instead of omega^k. */
    for (size_t i = 0; i < ctx->n; ++i)
    {
        a[i] = mod_mul(a[i], w, ctx->q);

        w = mod_mul(w, ctx->psi, ctx->q);
    }

    ntt_cyclic(a, ctx->n, ctx->omega, ctx->q);
}


void ntt_inverse(const ntt_ctx *ctx, uint32_t *a)
{
    ntt_cyclic(
        a,
        ctx->n,
        ctx->omega_inv,
        ctx->q
    );

    /* Apply the inverse twist and the factor 1/n */
    uint32_t w = ctx->n_inv;

    for (size_t i = 0; i < ctx->n; ++i)
    {
        a[i] = mod_mul(a[i], w, ctx->q);

        w = mod_mul(w, ctx->psi_inv, ctx->q);
    }
}
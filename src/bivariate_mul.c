#include "bivariate.h"
#include "crt.h"
#include "modular.h"
#include "ntt.h"

#include <stdlib.h>

#define BASE (INT64_C(1) << LIMB_BITS)
#define HALF_BASE (BASE / 2)
/* NTT primes with common generator 3. Support negacyclic transforms up to N = 2^20.
 * It also provide sufficient range for exact CRT reconstruction.
 */
#define NTT_Q0 UINT32_C(998244353)
#define NTT_Q1 UINT32_C(1004535809)
#define NTT_GENERATOR UINT32_C(3)

_Static_assert(LIMB_BITS == 16 && LIMB_COUNT == 4,
               "This backend expects four 16-bit limbs");

static void transform_limbs(
    const ntt_ctx *ctx,
    const int32_t *limbs,
    uint32_t *hat
)
{
    size_t n = ctx->n;

    for (size_t j = 0; j < LIMB_COUNT; ++j)
    {
        for (size_t i = 0; i < n; ++i)
        {
            hat[j * n + i] = mod_from_i64(
                limbs[j * n + i],
                ctx->q
            );
        }

        ntt_forward(ctx, hat + j * n);
    }
}

static void mul_mod_prime(
    const ntt_ctx *ctx,
    const int32_t *a,
    const int32_t *b,
    uint32_t *a_hat,
    uint32_t *b_hat,
    uint32_t *out
)
{
    size_t n = ctx->n;
    uint32_t q = ctx->q;

    transform_limbs(ctx, a, a_hat);
    transform_limbs(ctx, b, b_hat);

    for (size_t j = 0; j < LIMB_COUNT; ++j)
    {
        for (size_t i = 0; i < n; ++i)
        {
            uint32_t sum = 0;

            /* MSF layout: retain pairs with
             * u + v = LIMB_COUNT - 1 + j.
             */
            for (size_t u = j; u < LIMB_COUNT; ++u)
            {
                size_t v = LIMB_COUNT - 1 + j - u;

                uint32_t p = mod_mul(
                    a_hat[u * n + i],
                    b_hat[v * n + i],
                    q
                );

                sum = mod_add(sum, p, q);
            }

            out[j * n + i] = sum;
        }

        ntt_inverse(ctx, out + j * n);
    }
}

static void reconstruct_and_normalize(
    const crt2_ctx *crt,
    const uint32_t *r0,
    const uint32_t *r1,
    size_t n,
    int32_t *out
)
{
    for (size_t i = 0; i < n; ++i)
    {
        int64_t carry = 0;

        for (size_t j = LIMB_COUNT; j > 0; --j)
        {
            size_t index = (j - 1) * n + i;

            int64_t value = crt2_reconstruct_centered(
                crt,
                r0[index],
                r1[index]
            ) + carry;

            int64_t r = value % BASE;

            if (r >= HALF_BASE)
                r -= BASE;
            else if (r < -HALF_BASE)
                r += BASE;

            out[index] = (int32_t)r;

            carry = (value - r) / BASE;
        }

        /* The final carry is a multiple of 2^64. */
    }
}

bool bivariate_mul_ntt(
    const int32_t *a,
    const int32_t *b,
    size_t n,
    int32_t *out
)
{
    ntt_ctx ctx0, ctx1;
    crt2_ctx crt;

    if (a == NULL || b == NULL || out == NULL)
        return false;

    if (!ntt_init(&ctx0, n, NTT_Q0, NTT_GENERATOR) ||
        !ntt_init(&ctx1, n, NTT_Q1, NTT_GENERATOR) ||
        !crt2_init(&crt, NTT_Q0, NTT_Q1))
        return false;

    if (n > SIZE_MAX / (4 * LIMB_COUNT * sizeof(uint32_t)))
        return false;

    /* A retained limb contains at most LIMB_COUNT products */
    uint64_t bound =
        (uint64_t)LIMB_COUNT * n * HALF_BASE * HALF_BASE;

    if (bound >= crt.modulus / 2)
        return false;

    size_t count = LIMB_COUNT * n;

    for (size_t i = 0; i < count; ++i)
    {
        if (a[i] < -HALF_BASE || a[i] >= HALF_BASE ||
            b[i] < -HALF_BASE || b[i] >= HALF_BASE)
            return false;
    }

    uint32_t *work = malloc(4 * count * sizeof(*work));

    if (work == NULL)
        return false;

    uint32_t *a_hat = work;
    uint32_t *b_hat = a_hat + count;
    uint32_t *r0 = b_hat + count;
    uint32_t *r1 = r0 + count;

    mul_mod_prime(&ctx0, a, b, a_hat, b_hat, r0);

    mul_mod_prime(&ctx1, a, b, a_hat, b_hat, r1);

    reconstruct_and_normalize(&crt, r0, r1, n, out);

    free(work);

    return true;
}
#ifndef NTT_H
#define NTT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct
{
    size_t n;
    uint32_t q;
    uint32_t psi;
    uint32_t omega;
    uint32_t psi_inv;
    uint32_t omega_inv;
    uint32_t n_inv;
} ntt_ctx;

/* q must be prime and g must generate a primitive 2n-th root
 * n must be a nonzero power of two and 2n must divide q-1
 */
bool ntt_init(
    ntt_ctx *ctx,
    size_t n,
    uint32_t q,
    uint32_t g
);
/* In place transforms on n reduced residues in natural order
 * Ctx must have been initialized successfully
 */
void ntt_forward(const ntt_ctx *ctx, uint32_t *a);

void ntt_inverse(const ntt_ctx *ctx, uint32_t *a);
#endif
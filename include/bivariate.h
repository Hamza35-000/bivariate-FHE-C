#ifndef BIVARIATE_H
#define BIVARIATE_H
#include <stddef.h>
#include "decomposition.h"
#include <stdbool.h>

/* Caller provides n coefficients and LIMB_COUNT * n limbs.
 * Buffers must not overlap.
 * Limb j, coefficient i: limbs[j*n+i].
 */

void bivariate_decompose(
    const uint64_t *coeffs,
    size_t n,
    int32_t *limbs
);

void bivariate_compose(
    const int32_t *limbs,
    size_t n,
    uint64_t *coeffs
);

/* Inputs must be centered.
 * out may equal a or b exactly.
 * Partial buffer overlap is not supported.
 */

void bivariate_add_lazy(
    const int32_t *a,
    const int32_t *b,
    size_t n,
    int32_t *out
);

void bivariate_add(
    const int32_t *a,
    const int32_t *b,
    size_t n,
    int32_t *out
);


/**
 * Computes the negacyclic product modulo 2^64 by using centered input/output limbs.
 * We have the following constraints:
 * - n must be a power of 2 (maximum 2^20).
 * - All the buffers must hold exactly LIMB_COUNT * n elements.
 * - 'out' can safely alias 'a' or 'b' entirely but partial overlaps are forbidden.
 * 
 * return true on success or false if parameters are invalid, 
 * inputs are not centered, or memory allocation fails.
 */

bool bivariate_mul_ntt(
    const int32_t *a,
    const int32_t *b,
    size_t n,
    int32_t *out
);
#endif
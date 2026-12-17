#ifndef BIVARIATE_H
#define BIVARIATE_H

#include <stddef.h>
#include "decomposition.h"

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

#endif
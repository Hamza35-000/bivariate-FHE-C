#ifndef BIVARIATE_H
#define BIVARIATE_H

#include <stddef.h>
#include "decomposition.h"

/* Caller provides n coefficients and LIMB_COUNT * n limbs.
 * Buffers must not overlap
 * Limb j , coefficient i: limbs[j*n+i].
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

#endif
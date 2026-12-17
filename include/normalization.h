#ifndef NORMALIZATION_H
#define NORMALIZATION_H

#include <stddef.h>
#include "decomposition.h"

/* Normalize LIMB_COUNT * n signed digits
 * in place modulo 2^64.
 */

void bivariate_normalize(
    int32_t *limbs,
    size_t n
);

#endif
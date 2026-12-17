#ifndef DECOMPOSITION_H
#define DECOMPOSITION_H

#include <stdint.h>

#define LIMB_BITS 16u
#define LIMB_COUNT 4u

/* Centered digits with the most significant first. */
void decompose_u64(
    uint64_t a,
    int32_t digits[LIMB_COUNT]
);

/* Reconstruction mod 2^64 */
uint64_t compose_u64(
    const int32_t digits[LIMB_COUNT]
);

#endif
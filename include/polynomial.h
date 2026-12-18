#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include <stdint.h>
#include <stddef.h>

/* Negacyclic product mod X^n + 1 and 2^64.
 * Each buffer contains n coefficients (n > 0)
 * out must not overlap either input
 */

void poly_mul_negacyclic_ref(
    const uint64_t *a,
    const uint64_t *b,
    size_t n,
    uint64_t *out
);

#endif
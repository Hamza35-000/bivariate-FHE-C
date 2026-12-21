#ifndef CRT_H
#define CRT_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    uint32_t q0;
    uint32_t q1;
    uint32_t q0_inv;
    uint64_t modulus;
} crt2_ctx;

/* q0 and q1 must be distinct primes, primality is assumed */
bool crt2_init(
    crt2_ctx *ctx,
    uint32_t q0,
    uint32_t q1
);

/* Requires initialized ctx and residues ri in [0, qi[ */
uint64_t crt2_reconstruct(
    const crt2_ctx *ctx,
    uint32_t r0,
    uint32_t r1
);

/* Returns the centered representative in [-Q/2, Q/2[ */
int64_t crt2_reconstruct_centered(
    const crt2_ctx *ctx,
    uint32_t r0,
    uint32_t r1
);

#endif
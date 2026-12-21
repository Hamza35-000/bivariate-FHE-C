#ifndef MODULAR_H
#define MODULAR_H

#include <stdint.h>

/* q >= 2 operands of add,sub,mul and pow are in [0, q[ */
uint32_t mod_add(uint32_t a, uint32_t b, uint32_t q);

uint32_t mod_sub(uint32_t a, uint32_t b, uint32_t q);

uint32_t mod_mul(uint32_t a, uint32_t b, uint32_t q);

uint32_t mod_pow(uint32_t a, uint64_t e, uint32_t q);

uint32_t mod_from_i64(int64_t a, uint32_t q);

/* Requires prime q and 0 < a < q */
uint32_t mod_inv_prime(uint32_t a, uint32_t q);

#endif
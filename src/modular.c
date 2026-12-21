#include "modular.h"

#include <assert.h>

uint32_t mod_add(uint32_t a, uint32_t b, uint32_t q)
{
    uint64_t sum = (uint64_t)a + b;

    return (uint32_t)(sum % q);
}

uint32_t mod_sub(uint32_t a, uint32_t b, uint32_t q)
{
    if (a >= b)
        return a - b;

    return q - (b - a);
}

uint32_t mod_mul(uint32_t a, uint32_t b, uint32_t q)
{
    return (uint32_t)(((uint64_t)a * b) % q);
}

uint32_t mod_pow(uint32_t a, uint64_t e, uint32_t q)
{
    uint32_t result = 1;

    while (e != 0)
    {
        if (e & 1)
            result = mod_mul(result, a, q);

        a = mod_mul(a, a, q);
        e >>= 1;
    }

    return result;
}

uint32_t mod_from_i64(int64_t a, uint32_t q)
{
    int64_t r = a % (int64_t)q;

    if (r < 0)
        r += q;

    return (uint32_t)r;
}

uint32_t mod_inv_prime(uint32_t a, uint32_t q)
{
    assert(a != 0 && a < q);

    return mod_pow(a, q - 2, q);
}
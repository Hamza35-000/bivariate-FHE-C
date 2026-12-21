#include "modular.h"

#include <assert.h>
#include <stdio.h>

int main(void)
{
    uint32_t q = 17;

    assert(mod_add(15, 5, q) == 3);
    assert(mod_sub(3, 5, q) == 15);
    assert(mod_sub(5, 3, q) == 2);
    assert(mod_mul(7, 5, q) == 1);

    assert(mod_pow(3, 4, q) == 13);
    assert(mod_pow(3, 0, q) == 1);
    assert(mod_inv_prime(5, q) == 7);

    assert(mod_from_i64(-3, q) == 14);
    assert(mod_from_i64(-17, q) == 0);

  /* Test boundary values. */
    q = UINT32_MAX;

    assert(mod_add(q - 1, q - 1, q) == q - 2);
    assert(mod_mul(q - 1, q - 1, q) == 1);
    assert(mod_from_i64(INT64_MIN, 2) == 0);

    puts("Modular arithmetic tests passed.");

    return 0;
}
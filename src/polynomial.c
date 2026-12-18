#include "polynomial.h"

void poly_mul_negacyclic_ref(
    const uint64_t *a,
    const uint64_t *b,
    size_t n,
    uint64_t *out
)
{
    for (size_t i = 0; i < n; ++i)
    {
        out[i] = 0;
    }

    for (size_t i = 0; i < n; ++i)
    {
        for (size_t j = 0; j < n; ++j)
        {
            uint64_t product = a[i] * b[j];

            size_t k = i + j;

            if (k < n)
                out[k] += product;
            else
                out[k - n] -= product;
        }
    }
}
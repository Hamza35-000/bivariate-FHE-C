# Bivariate-FHE-C

Experimental C implementation of bivariate polynomial arithmetic for fully homomorphic encryption (FHE).

## Current features

- Centered radix-2^16 decomposition and reconstruction.
- Limb-major polynomial representation.
- Lazy bivariate addition.
- Centered carry normalization.
- Reference negacyclic polynomial multiplication modulo 2^64.
- Modular arithmetic and two-prime CRT reconstruction.
- Forward and inverse negacyclic NTT using radix-2 butterflies.
- Bivariate polynomial multiplication using NTT and CRT.
- Unit tests and comparison with reference multiplication.

## Build and test

Requires a C11 compiler and GNU Make.

```sh
make test
```

## Next steps

- Performance benchmarks.

## References

- Georgieva Belorgey et al., [Revisiting Key Decomposition Techniques for FHE: Simpler, Faster and More Generic](https://eprint.iacr.org/2023/771).
- Koçer et al., [IO-Optimized Design-Time Configurable Negacyclic Seven-Step NTT Architecture for FHE Applications](https://eprint.iacr.org/2024/1889).

## Status

Work in progress.
This is an experimental arithmetic prototype.
The modular backend assumes valid prime moduli and is not yet fully optimized or constant-time.
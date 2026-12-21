# Bivariate-FHE-C

Experimental C implementation of bivariate polynomial arithmetic for fully homomorphic encryption (FHE).

## Current features

- Centered radix-2^16 decomposition and reconstruction.
- Limb-major polynomial representation.
- Lazy bivariate addition.
- Centered carry normalization.
- Reference negacyclic polynomial multiplication modulo 2^64.
- Modular arithmetic and two-prime CRT reconstruction.
- Negacyclic NTT (in progress, parameter initialization implemented).
- Unit tests.

## Build and test

Requires a C11 compiler and GNU Make.

```sh
make test
```

## Next steps

- Forward and inverse negacyclic NTT.
- Radix-2 NTT optimization.
- NTT-based bivariate polynomial multiplication.
- Performance benchmarks.

## References

- Georgieva Belorgey et al., [Revisiting Key Decomposition Techniques for FHE: Simpler, Faster and More Generic](https://eprint.iacr.org/2023/771).
- Koçer et al., [IO-Optimized Design-Time Configurable Negacyclic Seven-Step NTT Architecture for FHE Applications](https://eprint.iacr.org/2024/1889).

## Status

Work in progress. 
This is an experimental arithmetic prototype.
The modular backend assumes valid prime moduli and is neither optimized nor constant-time yet
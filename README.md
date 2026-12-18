
# Bivariate-FHE-C

Experimental C implementation of bivariate polynomial arithmetic for fully homomorphic encryption (FHE).

## Current features

- Centered radix-2^16 decomposition and reconstruction.
- Limb-major polynomial representation.
- Lazy bivariate addition.
- Centered carry normalization.
- Reference negacyclic polynomial multiplication modulo 2^64.
- Unit tests.

## Build and test

Requires a C11 compiler and GNU Make.

```sh
make test
```

## Next steps

- Modular arithmetic and CRT reconstruction.
- Forward and inverse NTT.
- NTT-based bivariate polynomial multiplication.
- Performance benchmarks.

## Status

Work in progress. This is an experimental arithmetic prototype.

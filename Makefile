CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror

SOURCES = src/decomposition.c src/bivariate.c \
          src/normalization.c src/polynomial.c \
          src/modular.c src/crt.c src/ntt.c \
          src/bivariate_mul.c

HEADERS = $(wildcard include/*.h)

TESTS = build/test_decomposition \
        build/test_bivariate \
        build/test_normalization \
        build/test_polynomial \
        build/test_modular \
        build/test_crt \
        build/test_ntt \
        build/test_bivariate_mul

.PHONY: all test clean

all: $(TESTS)

build:
	mkdir -p build

build/test_%: tests/test_%.c $(SOURCES) $(HEADERS) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter %.c,$^) -o $@

test: all
	@set -e; for t in $(TESTS); do ./$$t; done

clean:
	rm -rf build
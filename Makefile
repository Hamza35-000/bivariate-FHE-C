CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror

SOURCES = src/decomposition.c src/bivariate.c \
          src/normalization.c src/polynomial.c

HEADERS = $(wildcard include/*.h)

TESTS = build/test_decomposition \
        build/test_bivariate \
        build/test_normalization \
        build/test_polynomial

.PHONY: all test clean

all: $(TESTS)

build:
	mkdir -p build

build/test_%: tests/test_%.c $(SOURCES) $(HEADERS) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter %.c,$^) -o $@

test: all
	./build/test_decomposition
	./build/test_bivariate
	./build/test_normalization
	./build/test_polynomial

clean:
	rm -rf build
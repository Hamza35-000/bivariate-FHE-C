CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror

.PHONY: all test clean

all: build/test_decomposition build/test_bivariate

build:
	mkdir -p build

build/test_decomposition: src/decomposition.c tests/test_decomposition.c include/decomposition.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter %.c,$^) -o $@

build/test_bivariate: src/decomposition.c src/bivariate.c tests/test_bivariate.c include/decomposition.h include/bivariate.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter %.c,$^) -o $@

test: all
	./build/test_decomposition
	./build/test_bivariate

clean:
	rm -rf build
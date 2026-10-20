CC      ?= cc
CFLAGS  ?= -O2 -g -Wall -Wextra
LDFLAGS ?=

SRC = src/bundle.c src/extract.c

all: bundlex

bundlex: src/main.c $(SRC) src/bundle.h src/extract.h
	$(CC) $(CFLAGS) -o $@ src/main.c $(SRC) $(LDFLAGS)

# libFuzzer harness for the archive reader: make fuzz CC=clang
fuzz: fuzz/fuzz_bundle.c src/bundle.c
	$(CC) -g -O1 -fsanitize=fuzzer,address -Isrc -o fuzz_bundle fuzz/fuzz_bundle.c src/bundle.c

test: bundlex
	sh tests/run.sh ./bundlex

clean:
	rm -f bundlex fuzz_bundle

.PHONY: all fuzz test clean

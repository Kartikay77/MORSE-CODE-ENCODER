CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
.PHONY: all test clean
all: encoder decoder

encoder: micro\ MORSE\ CODE\ ENCODER.c morse.h
	$(CC) $(CPPFLAGS) $(CFLAGS) "micro MORSE CODE ENCODER.c" $(LDFLAGS) -o $@

decoder: micro\ MORSE\ CODE\ DECODER.c morse.h
	$(CC) $(CPPFLAGS) $(CFLAGS) "micro MORSE CODE DECODER.c" $(LDFLAGS) -o $@

test: all
	python3 tests/test_morse.py

clean:
	rm -f encoder decoder

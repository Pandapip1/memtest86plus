# SPDX-License-Identifier: GPL-2.0
#
# Host-compiled unit tests. Set M32=-m32 to build them as 32-bit code, as the
# i586 build does (needs gcc-multilib).

CC ?= gcc
M32 ?=

CFLAGS = -std=gnu11 -Wall -Wextra -Wshadow -fno-builtin $(M32) -I.

all: check

div64_test: div64_test.c ../../lib/div64.c div64.h
	$(CC) $(CFLAGS) -o $@ div64_test.c ../../lib/div64.c

check: div64_test
	./div64_test

clean:
	rm -f div64_test

.PHONY: all check clean

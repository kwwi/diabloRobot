CC      ?= gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -O2 -Iinclude
LDLIBS  ?= -lm

SRCS := $(wildcard src/*.c)
BINS := $(patsubst src/%.c,bin/%,$(SRCS))

.PHONY: all test clean

all: $(BINS)

bin:
	mkdir -p bin

bin/%: src/%.c include/qi_test.h | bin
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS) $(PTHREAD_$@)

# pthread programs
PTHREAD_bin/44_factor_threads = -pthread
PTHREAD_bin/45_spsc_ring = -pthread

bin/44_factor_threads: src/44_factor_threads.c include/qi_test.h | bin
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS) -pthread

bin/45_spsc_ring: src/45_spsc_ring.c include/qi_test.h | bin
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS) -pthread

test: all
	@fail=0; \
	for b in $(BINS); do \
	  echo "== $$b =="; \
	  ./$$b || fail=1; \
	done; \
	exit $$fail

clean:
	rm -rf bin

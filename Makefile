CC      = gcc
CFLAGS  = -Wall -Wextra -std=gnu11 -g -pthread
BINS    = director generator cashier security technician visitor

all: $(addprefix bin/,$(BINS))

bin/%: src/%.c src/common.h
	@mkdir -p bin
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf bin

.PHONY: all clean
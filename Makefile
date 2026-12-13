CC      = gcc
CFLAGS  = -Wall -Wextra -std=gnu11 -g -pthread
BINS    = director generator cashier security technician visitor

all: $(addprefix bin/,$(BINS))

bin/%: src/%.c src/common.h src/log.c src/log.h src/process.c src/process.h
	@mkdir -p bin
	$(CC) $(CFLAGS) -o $@ $< src/log.c src/process.c

clean:
	rm -rf bin

.PHONY: all clean
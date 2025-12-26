CC = gcc
CFLAGS = -Wall -pedantic -std=c99 -pthread -O2 -Iinclude
OBJS = objs/buffer.o objs/main.o
BIN = bin/prodcons_priority

.PHONY: all test clean

#regola predefinita
all : $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

objs/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(BIN)
	bash tests/test.sh

clean:
	rm -f objs/* bin/*
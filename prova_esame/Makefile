CC=gcc
CFLAGS= -Wall -std=c99 -pthread -O2 -D_POSIX_C_SOURCE=200809L

OBJS=main.o worker.o queue.o barrier.o

.PHONY: clean

sorter: $(OBJS)
	$(CC) $(CFLAGS) -o sorter $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o

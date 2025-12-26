CC=gcc
CFLAGS=-Wall -Wextra -std=c99

# File sorgenti
SRC=main.c
HDR=matmacros.h

# Nome eseguibile finale
TARGET=matmain

.PHONY: clean build cleanall

build: matmain clean

$(TARGET): $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

cleanall: clean
	rm -f $(TARGET)

clean:
	rm -f *.o
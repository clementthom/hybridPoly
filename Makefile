CC=gcc
CFLAGS=-Wall -O2
LIBS=-lportaudio -lm

all: main
main: src/main.c
	$(CC) $(CFLAGS) -o main src/main.c $(LIBS)
clean:
	rm -f main

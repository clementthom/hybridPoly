CC=gcc
CFLAGS=-Wall -O2
LIBS=-lportaudio -lm

all: main
main: main.c
	$(CC) $(CFLAGS) -o main main.c $(LIBS)
clean:
	rm -f main

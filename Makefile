CC=gcc
CFLAGS=-Wall -O2
DEBUG_CFLAGS=-Wall -g -O0
LIBS=-lportaudio -lm


all: main
main: src/main.c
	$(CC) $(CFLAGS) -o main src/main.c $(LIBS)

debug: src/main.c
	$(CC) $(DEBUG_CFLAGS) -o main src/main.c $(LIBS)

oscillator: src/oscillator.c
	$(CC) $(CFLAGS) -o oscillator src/oscillator.c $(LIBS)
	
clean:
	rm -f main

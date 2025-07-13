CC=gcc
CFLAGS=-Wall -O2 -Iinclude
DEBUG_CFLAGS=-Wall -g -O0 -Iinclude
LIBS=-lportaudio -lm
TARGET=main

# Source files
SRC_DIR=src
MAIN_SRC=$(SRC_DIR)/main.c
OSCILLATOR_SRC=$(SRC_DIR)/sound/oscillator.c
ANALOGPROCESSING_SRC=$(SRC_DIR)/sound/analogProcessing.c

# Object files
OBJ_DIR=build
MAIN_OBJ=$(OBJ_DIR)/main.o
OSCILLATOR_OBJ=$(OBJ_DIR)/sound_oscillator.o
ANALOGPROCESSING_OBJ=$(OBJ_DIR)/sound_analogProcessing.o

OBJ_FILES=$(MAIN_OBJ) $(OSCILLATOR_OBJ) $(ANALOGPROCESSING_OBJ)

.PHONY: all clean debug

all: $(TARGET)

$(TARGET): $(OBJ_FILES)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/sound/%.o: $(SRC_DIR)/sound/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/main.o: $(MAIN_SRC)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/sound_oscillator.o: $(OSCILLATOR_SRC)
	@mkdir -p $(OBJ_DIR)/sound
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/sound_analogProcessing.o: $(ANALOGPROCESSING_SRC)
	@mkdir -p $(OBJ_DIR)/sound
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS=$(DEBUG_CFLAGS)
debug: $(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# Additional rules for specific builds
oscillator: $(OSCILLATOR_OBJ)
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

analogProcessing: $(ANALOGPROCESSING_OBJ)
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

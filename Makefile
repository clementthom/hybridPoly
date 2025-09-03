CC=gcc
CFLAGS=-Wall -O2 -Iinclude
DEBUG_CFLAGS=-Wall -g -O0 -Iinclude
LIBS=-lportaudio -lm -lrt #-lrt to use timer and real-time management
TARGET=main

# Source files
SRC_DIR=src
MAIN_SRC=$(SRC_DIR)/main.c
OSCILLATOR_SRC=$(SRC_DIR)/sound/oscillator.c
ENVELOP_SRC=$(SRC_DIR)/sound/envelop.c

# Object files
OBJ_DIR=build
MAIN_OBJ=$(OBJ_DIR)/main.o
OSCILLATOR_OBJ=$(OBJ_DIR)/sound_oscillator.o
ENVELOP_OBJ=$(OBJ_DIR)/sound_envelop.o

OBJ_FILES=$(MAIN_OBJ) $(OSCILLATOR_OBJ) $(ENVELOP_OBJ)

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

$(OBJ_DIR)/sound_envelop.o: $(ENVELOP_SRC)
	@mkdir -p $(OBJ_DIR)/sound
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS=$(DEBUG_CFLAGS)
debug: $(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# Additional rules for specific builds
oscillator: $(OSCILLATOR_OBJ)
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

envelop: $(ENVELOP_OBJ)
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

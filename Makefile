
CC = clang
CFLAGS = -Wall -Wextra -std=c11 -g
RAYLIB_FLAGS = $(shell pkg-config --cflags --libs raylib)

TARGET = euclid

SOURCES = main.c $(wildcard domain/*.c) \
          $(wildcard services/*.c) \
          $(wildcard ui/*.c)

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) $(RAYLIB_FLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean

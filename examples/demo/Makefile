CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wshadow -O2 -pthread

TARGET = demo
SOURCES = demo.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude

TARGET = microagent
SOURCES = src/main.c src/procfs.c src/output.c src/output_http.c

$(TARGET): $(SOURCES) include/procfs.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $(TARGET)

.PHONY: clean

clean:
	rm -f $(TARGET)

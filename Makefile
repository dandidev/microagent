CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wshadow -O2
CPPFLAGS = -Iinclude -D_POSIX_C_SOURCE=200809L

TARGET = microagent
SOURCES = src/main.c src/procfs.c src/output.c src/output_http.c src/encoder.c src/encoder_prometheus.c src/metrics.c src/scheduler.c src/config.c

$(TARGET): $(SOURCES) include/procfs.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $(TARGET)

.PHONY: clean

clean:
	rm -f $(TARGET)

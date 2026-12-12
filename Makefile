VERSION ?= 0.1.0

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wshadow -O2
CPPFLAGS = -Iinclude -D_POSIX_C_SOURCE=200809L

WITH_STATUS ?= 1
WITH_STAT ?= 1
WITH_IO ?= 1
WITH_FD ?= 1
WITH_DNS ?= 1
WITH_OUTPUT_HTTP_PUSH ?= 1
WITH_OUTPUT_HTTP_PULL ?= 0
WITH_OUTPUT_STDOUT ?= 1

CPPFLAGS += -DMICROAGENT_VERSION=\"$(VERSION)\"
CPPFLAGS += -DWITH_STATUS=$(WITH_STATUS)
CPPFLAGS += -DWITH_STAT=$(WITH_STAT)
CPPFLAGS += -DWITH_IO=$(WITH_IO)
CPPFLAGS += -DWITH_FD=$(WITH_FD)
CPPFLAGS += -DWITH_DNS=$(WITH_DNS)
CPPFLAGS += -DWITH_OUTPUT_HTTP_PUSH=$(WITH_OUTPUT_HTTP_PUSH)
CPPFLAGS += -DWITH_OUTPUT_HTTP_PULL=$(WITH_OUTPUT_HTTP_PULL)
CPPFLAGS += -DWITH_OUTPUT_STDOUT=$(WITH_OUTPUT_STDOUT)

LOG_LEVEL ?= INFO

VALID_LOG_LEVELS := ERROR WARN INFO DEBUG

ifneq ($(words $(LOG_LEVEL)),1)
$(error Expected exactly one LOG_LEVEL)
endif

ifeq ($(filter $(VALID_LOG_LEVELS),$(LOG_LEVEL)),)
$(error Invalid LOG_LEVEL: $(LOG_LEVEL). Expected: $(VALID_LOG_LEVELS))
endif

CPPFLAGS += -DLOG_LEVEL=LOG_LEVEL_$(LOG_LEVEL)

TARGET = microagent

SOURCES = src/main.c \
          src/procfs.c \
          src/output.c \
          src/encoder.c \
          src/encoder_prometheus.c \
          src/metrics.c \
          src/scheduler.c \
          src/config.c \
          src/collector.c \
          src/process.c \
          src/log.c \
          src/signals.c

ifeq ($(WITH_STATUS),1)
SOURCES += src/collector_status.c
endif

ifeq ($(WITH_STAT),1)
SOURCES += src/collector_stat.c
endif

ifeq ($(WITH_IO),1)
SOURCES += src/collector_io.c
endif

ifeq ($(WITH_FD),1)
SOURCES += src/collector_fd.c
endif

ifeq ($(WITH_OUTPUT_HTTP_PUSH),1)
SOURCES += src/output_http_push.c
endif

ifeq ($(WITH_OUTPUT_STDOUT),1)
SOURCES += src/output_stdout.c
endif

ifeq ($(WITH_OUTPUT_HTTP_PULL),1)
PKG_CONFIG ?= pkg-config
MHD_LIBS := $(shell $(PKG_CONFIG) --libs 'libmicrohttpd >= 1.0' 'libmicrohttpd < 2.0')
ifeq ($(strip $(MHD_LIBS)),)
$(error WITH_OUTPUT_HTTP_PULL=1 requires the GNU libmicrohttpd 1.x development package and pkg-config)
endif
CPPFLAGS += $(shell $(PKG_CONFIG) --cflags libmicrohttpd)
SOURCES += src/output_http_pull.c
endif

HEADERS = $(wildcard include/*.h)

$(TARGET): $(SOURCES) $(HEADERS) FORCE
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $(TARGET) $(MHD_LIBS)

.PHONY: clean FORCE

FORCE:

clean:
	rm -f $(TARGET)

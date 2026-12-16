
VERSION ?= 0.2.1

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

# Benchmark build configuration

BENCHMARK_DIR = benchmarks/bin

BENCHMARK_VARIANTS = stdout http-push http-pull \
                     stdout-http-push stdout-http-pull \
                     http-push-http-pull full

BENCHMARK_TARGETS = $(addprefix build-benchmark-variant-,$(BENCHMARK_VARIANTS))
BENCHMARK_BINARIES = $(addprefix $(BENCHMARK_DIR)/microagent-,$(BENCHMARK_VARIANTS))

BENCHMARK_SUFFIX ?=
BENCHMARK_ARGS ?=

.PHONY: clean FORCE benchmark-build benchmark-variants \
        benchmark-variants-static benchmark-clean \
        benchmark benchmark-full $(BENCHMARK_TARGETS)

# Benchmark build targets

benchmark-build: benchmark-variants benchmark-variants-static

benchmark-variants: $(BENCHMARK_TARGETS)

benchmark-variants-static:
	docker build --target build-env --build-arg WITH_OUTPUT_HTTP_PULL=1 -t microagent-build .
	docker run --rm --user "$$(id -u):$$(id -g)" \
		-v "$(CURDIR):/build" -w /build \
		-e PKG_CONFIG_PATH=/usr/local/lib/pkgconfig \
		microagent-build make benchmark-variants \
		CC="gcc -static -s" PKG_CONFIG="pkgconf --static" \
		VERSION=$(VERSION) LOG_LEVEL=$(LOG_LEVEL) WITH_DNS=$(WITH_DNS) \
		BENCHMARK_SUFFIX=-static

build-benchmark-variant-stdout:                 OUTPUTS = 1 0 0
build-benchmark-variant-http-push:              OUTPUTS = 0 1 0
build-benchmark-variant-http-pull:              OUTPUTS = 0 0 1
build-benchmark-variant-stdout-http-push:       OUTPUTS = 1 1 0
build-benchmark-variant-stdout-http-pull:       OUTPUTS = 1 0 1
build-benchmark-variant-http-push-http-pull:    OUTPUTS = 0 1 1
build-benchmark-variant-full:                   OUTPUTS = 1 1 1

$(BENCHMARK_TARGETS): build-benchmark-variant-%:
	mkdir -p $(BENCHMARK_DIR)
	$(MAKE) TARGET=$(BENCHMARK_DIR)/microagent-$*$(BENCHMARK_SUFFIX) \
		WITH_STATUS=1 WITH_STAT=1 WITH_IO=1 WITH_FD=1 \
		WITH_OUTPUT_STDOUT=$(word 1,$(OUTPUTS)) \
		WITH_OUTPUT_HTTP_PUSH=$(word 2,$(OUTPUTS)) \
		WITH_OUTPUT_HTTP_PULL=$(word 3,$(OUTPUTS)) \
		$(BENCHMARK_DIR)/microagent-$*$(BENCHMARK_SUFFIX)

# Benchmark execution targets

benchmark:
	./benchmarks/execution_efficiency.sh $(BENCHMARK_ARGS)

benchmark-full:
	./benchmarks/execution_efficiency.sh --syscalls $(BENCHMARK_ARGS)

# Cleanup targets

benchmark-clean:
	rm -f $(BENCHMARK_BINARIES) $(addsuffix -static,$(BENCHMARK_BINARIES))

FORCE:

clean: benchmark-clean
	rm -f $(TARGET)

#include <string.h>

#include "encoder.h"
#include "output.h"
#include "scheduler.h"
#include "config.h"
#include "collector.h"
#include "process.h"
#include "log.h"
#include "signals.h"

#define MAX_ENCODER_CAPACITY (128 * 1024)

typedef enum {
    TRANSMISSION_PENDING,
    TRANSMISSION_ACTIVE,
    TRANSMISSION_FAILED
} transmission_state_t;

// Positive results are encoded byte counts. Zero indicates an empty encoding.
static int collect_and_encode(process_t *process, metric_source_t *source, const metric_group_t *groups[],
                              char *buffer, size_t capacity) {
    if (!process_is_alive(process)) {
        if (process->pid > 0) {
            log_warn("Process lost: PID %ld", (long)process->pid);
        }

        if (!process->by_name) {
            log_info("Process terminated");
            return COLLECTION_PROCESS_TERMINATED;
        }

        process->pid = 0;
        source->pid = 0;

        if (process_discover(process) != 0) {
            return COLLECTION_PROCESS_UNAVAILABLE;
        }

        source->pid = process->pid;
        log_info("Process discovered: %s (PID: %ld)", process->name, (long)process->pid);
    }

    size_t group_count = 0;

    for (size_t i = 0; i < collector_count; i++) {
        const collector_t *collector = collectors[i];

        if (collector->collect(process->pid, collector->group) != 0) {
            log_warn("%s collection failed", collector->name);
        } else if (metrics_normalize(collector->group) != 0) {
            log_error("%s normalization failed", collector->name);
        } else {
            groups[group_count++] = collector->group;
        }
    }

    if (group_count == 0) {
        return COLLECTION_FAILED;
    }

    if (!process_is_alive(process)) {
        return COLLECTION_PROCESS_UNAVAILABLE;
    }

    int length = encoder->encode(groups, group_count, source, buffer, capacity);
    if (length < 0) {
        log_error("Encoding failed");
        return COLLECTION_ENCODING_FAILED;
    }

    if (length > 0) {
        log_debug("Encoded %d bytes", length);
    }

    return length;
}

typedef struct {
    process_t *process;
    metric_source_t *source;
    const metric_group_t **groups;
} collection_state_t;

static int collect_sample(void *context, char *buffer, size_t capacity) {
    collection_state_t *state = context;
    return collect_and_encode(state->process, state->source, state->groups, buffer, capacity);
}

static void log_metric_source(const process_t *process, const metric_source_t *source) {
    (void)process;
    (void)source;
    log_info("Hostname: %s", source->hostname);
    log_info("Process: %s", source->process);

    if (source->service[0] != '\0') {
        log_info("Service: %s", source->service);
    }

    if (source->instance[0] != '\0') {
        log_info("Instance: %s", source->instance);
    }

    if (process->by_name) {
        log_info("Monitoring mode: process name");
    } else {
        log_info("Monitoring mode: PID");
        log_info("PID: %ld", (long)process->pid);
    }
}

static int run_periodic(const config_t *config, const periodic_output_t *output,
                        collection_state_t *state, char *buffer, size_t capacity) {
    if (output->init(config) != 0) {
        log_error("Failed to initialize output");
        return 1;
    }

    log_metric_source(state->process, state->source);

    scheduler_t scheduler;
    transmission_state_t transmission = TRANSMISSION_PENDING;
    // Initialize scheduler
    if (scheduler_init(&scheduler, config->interval_ms) != 0) {
        log_error("Failed to initialize scheduler");
        output->cleanup();
        return 1;
    }

    while (signals_running()) {
        int length = collect_sample(state, buffer, capacity);

        if (length == COLLECTION_PROCESS_TERMINATED) {
            break;
        }

        if (length > 0) {
            if (output->send(buffer, (size_t)length) == 0) {
                if (transmission != TRANSMISSION_ACTIVE) {
                    log_info("Metrics transmission active");
                    transmission = TRANSMISSION_ACTIVE;
                }

                log_debug("Metrics sent successfully");
            } else if (signals_running()) {
                if (transmission != TRANSMISSION_FAILED) {
                    log_warn("Metrics transmission failed");
                    transmission = TRANSMISSION_FAILED;
                }
            }
        }

        // Skip waiting if shutdown was requested
        if (!signals_running()) {
            break;
        }

        if (scheduler_wait_next(&scheduler) != 0) {
            log_error("Scheduler wait failed");
            output->cleanup();
            return 1;
        }
    }

    output->cleanup();

    log_info("MicroAgent stopped");

    return 0;
}

int main(int argc, char **argv) {

    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        config_print_help();
        return 0;
    }

    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        config_print_version();
        return 0;
    }

    config_t config;
    process_t process;
    const metric_group_t *groups[collector_count + 1];
    metric_source_t source = {0};

    log_info("::MicroAgent");

    if (signals_init() != 0) {
        log_error("Failed to initialize signals");
        return 1;
    }

    if (collector_count == 0) {
        log_error("No collectors enabled");
        return 1;
    }

    if (config_init(&config) != 0) {
        log_error("Failed to initialize configuration");
        return 1;
    }

    if (config_load_env(&config) != 0) {
        log_error("Invalid environment configuration");
        config_print_help();
        return 1;
    }

    if (config_parse(&config, argc, argv) != 0) {
        log_error("Invalid configuration arguments");
        config_print_help();
        return 1;
    }

    if (process_init(&process, config.pid, config.process) != 0) {
        log_error("Process initialization failed");
        return 1;
    }

    if (metric_source_init(&source, &config) != 0) {
        log_error("Failed to initialize metric source");
        return 1;
    }

    strcpy(source.process, process.name);

    if (metrics_init() != 0) {
        log_error("Failed to initialize metrics");
        return 1;
    }

    // Calculate encoder buffer capacity
    for (size_t i = 0; i < collector_count; i++) {
        groups[i] = collectors[i]->group;
    }

    size_t capacity = encoder->capacity(groups, collector_count, &source);

    if (capacity == 0 || capacity > MAX_ENCODER_CAPACITY) {
        log_error("Invalid encoder buffer capacity: %zu bytes", capacity);
        return 1;
    }

    char buffer[capacity];

    log_debug("Encoder buffer capacity: %zu bytes", capacity);

    const output_t *selected = config.output;
    if (selected == NULL) {
        log_error("Unknown output: ");
        return 1;
    }

    collection_state_t state = {&process, &source, groups};
    switch (selected->trigger) {
    case OUTPUT_PERIODIC:
        return run_periodic(&config, &selected->driver.periodic, &state, buffer, capacity);
    case OUTPUT_REQUEST_DRIVEN: {
        log_metric_source(&process, &source);
        int status = selected->driver.serve(&config, buffer, capacity, collect_sample, &state);
        log_info("MicroAgent stopped");
        return status != 0;
    }
    }

    log_error("Invalid output trigger");
    return 1;
}

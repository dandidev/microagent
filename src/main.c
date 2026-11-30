#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
//#include <inttypes.h>

#include "encoder.h"
#include "output.h"
#include "scheduler.h"
#include "config.h"
#include "collector.h"
#include "process.h"

static volatile sig_atomic_t running = 1;

static void handle_signal(int sig) {
    (void)sig;
    running = 0;
}

static int signals_init(void) {
    struct sigaction sa = {0};

    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) != 0 || sigaction(SIGTERM, &sa, NULL) != 0) {
        return -1;
    }

    return 0;
}

int main(int argc, char **argv) {

    config_t config;
    process_t process;
    scheduler_t scheduler;
    const metric_group_t *groups[collector_count + 1];
    metric_source_t source = {0};

    char buffer[8192];

    if (signals_init() != 0) {
        fprintf(stderr, "Failed to initialize signals\n");
        return 1;
    }

    if (collector_count == 0) {
        fprintf(stderr, "No collectors enabled\n");
        return 1;
    }

    if (config_init(&config) != 0) {
        fprintf(stderr, "Failed to initialize configuration\n");
        return 1;
    }

    if (config_load_env(&config) != 0) {
        fprintf(stderr, "Invalid environment configuration\n");
        return 1;
    }

    if (config_parse(&config, argc, argv) != 0) {
        fprintf(stderr, "Invalid configuration arguments\n");
        return 1;
    }

    if (process_init(&process, config.pid, config.process) != 0) {
        fprintf(stderr, "Process initialization failed\n");
        return 1;
    }

    if (metric_source_init(&source, &config) != 0) {
        fprintf(stderr, "Failed to initialize metric source\n");
        return 1;
    }

    strcpy(source.process, process.name);

    if (metrics_init() != 0) {
        fprintf(stderr, "Failed to initialize metrics\n");
        return 1;
    }

    if (output->init(config.target_host, config.target_port) != 0) {
        fprintf(stderr, "Failed to initialize output\n");
        return 1;
    }

    printf("MicroAgent started\n");
    printf("Hostname: %s\n", source.hostname);
    printf("Process: %s\n", source.process);

    if (source.service[0] != '\0') {
        printf("Service: %s\n", source.service);
    }

    if (source.instance[0] != '\0') {
        printf("Instance: %s\n", source.instance);
    }

    if (process.by_name) {
        printf("Monitoring mode: process name\n");
    } else {
        printf("Monitoring mode: PID\n");
        printf("PID: %ld\n", (long)process.pid);
    }

    // Initialize scheduler
    if (scheduler_init(&scheduler, config.interval_ms) != 0) {
        fprintf(stderr, "Failed to initialize scheduler\n");
        output->cleanup();
        return 1;
    }

    while (running) {
        if (!process_is_alive(&process)) {
            if (process.pid > 0) {
                printf("Process lost: PID %ld\n", (long)process.pid);
            }

            if (!process.by_name) {
                fprintf(stderr, "Process terminated\n");
                break;
            }

            process.pid = 0;
            source.pid = 0;

            if (process_discover(&process) != 0) {
                if (scheduler_wait_next(&scheduler) != 0) {
                    output->cleanup();
                    return 1;
                }

                continue;
            }

            source.pid = process.pid;

            printf("Process discovered: %s (PID: %ld)\n",
                process.name, (long)process.pid);
        }

        size_t group_count = 0;

        for (size_t i = 0; i < collector_count; i++) {
            const collector_t *collector = collectors[i];

            // Collect metrics
            if (collector->collect(process.pid, collector->group) != 0) {
                fprintf(stderr, "%s collection failed\n", collector->name);
            } else {
                if (metrics_normalize(collector->group) != 0) {
                    fprintf(stderr, "%s normalization failed\n", collector->name);
                } else {
                    groups[group_count++] = collector->group;
                }
            }
        }

        if (group_count > 0 && process_is_alive(&process)) {
            // Encode metrics
            int length = encoder->encode(groups, group_count, &source, buffer, sizeof(buffer));

            if (length > 0) {
                printf("Encoded %d bytes\n", length);
                printf("%s", buffer);

                // Send metrics
                if (output->send(buffer, (size_t)length) == 0) {
                    printf("Metrics sent successfully\n");
                } else {
                    fprintf(stderr, "Metrics send failed\n");
                }
            } else {
                fprintf(stderr, "Encoding failed\n");
            }
        }

        if (scheduler_wait_next(&scheduler) != 0) {
            output->cleanup();
            return 1;
        }

        //printf("Overruns: %" PRIu64 ", missed: %" PRIu64 "\n", scheduler.overruns, scheduler.missed_cycles);
    }

    output->cleanup();

    return 0;
}
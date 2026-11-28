#include <stdio.h>
#include <unistd.h>
#include <signal.h>
//#include <inttypes.h>

#include "procfs.h"
#include "encoder.h"
#include "output.h"
#include "scheduler.h"
#include "config.h"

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
    scheduler_t scheduler;
    metrics_t metrics = {0};
    metric_source_t source = {0};
    
    char buffer[4096];

    if (signals_init() != 0) {
        fprintf(stderr, "Failed to initialize signals\n");
        return 1;
    }

    if (config_init(&config) != 0) {
        fprintf(stderr, "Failed to initialize configuration\n");
        return 1;
    }

    if (config_parse(&config, argc, argv) != 0) {
        fprintf(stderr, "Invalid configuration arguments\n");
        return 1;
    }

    if (metric_source_init(&source, config.pid) != 0) {
        fprintf(stderr, "Failed to initialize metric source\n");
        return 1;
    }

    if (procfs_read_comm(source.pid, source.process, sizeof(source.process)) != 0) {
        fprintf(stderr, "Failed to read process name\n");
        return 1;
    }

    if (metrics_init() != 0) {
        fprintf(stderr, "Failed to initialize metrics\n");
        return 1;
    }

    if (output->init(config.host, config.port) != 0) {
        fprintf(stderr, "Failed to initialize output\n");
        return 1;
    }

    printf("MicroAgent started\n");
    printf("Host: %s\n", source.host);
    printf("Process: %s\n", source.process);
    printf("PID: %d\n", (int)source.pid);

    // Initialize scheduler
    if (scheduler_init(&scheduler, config.interval_ms) != 0) {
        fprintf(stderr, "Failed to initialize scheduler\n");
        return 1;
    }

    while (running) {

        metrics.valid = 0;

        // Collect metrics
        if (procfs_read_status(config.pid, &metrics) != 0) {
            fprintf(stderr, "Failed to read process status\n");
        }
        if (procfs_read_stat(config.pid, &metrics) != 0) {
            fprintf(stderr, "Failed to read process stat\n");
        }

        if (metrics.valid != 0) {
            if (metrics_normalize(&metrics) != 0) {
                fprintf(stderr, "Failed to normalize metrics\n");
            } else {
                // Encode metrics
                int length = encoder->encode(&metrics, &source, buffer, sizeof(buffer));

                if (length > 0) {
                    printf("Encoded metrics (%d bytes):\n", length);
                    printf("%.*s", length, buffer);

                    // Send metrics
                    if (output->send(buffer, (size_t)length) == 0) {
                        printf("Metrics sent successfully\n");
                    } else {
                        printf("Send failed\n");
                    }

                } else {
                    fprintf(stderr, "Encoding failed or no metrics\n");
                }
            }
        }

        if (scheduler_wait_next(&scheduler) != 0) {
            return 1;
        }

        //printf("Overruns: %" PRIu64 ", missed: %" PRIu64 "\n", scheduler.overruns, scheduler.missed_cycles);
    }

    return 0;
}
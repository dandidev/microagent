#include <stdio.h>
#include <unistd.h>
#include <inttypes.h>
#include <signal.h>

#include "procfs.h"
#include "encoder.h"
#include "output.h"
#include "scheduler.h"

static volatile sig_atomic_t running = 1;

static void handle_signal(int sig) {
    (void)sig;
    running = 0;
}

int main(void) {

    struct sigaction sa = {0};
    pid_t pid = 779705; //getpid();

    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) != 0 || sigaction(SIGTERM, &sa, NULL) != 0) {
        return 1;
    }

    printf("MicroAgent started\n");
    printf("PID: %ld\n", (long)pid);

    const uint32_t interval_ms = 1000;
    
    scheduler_t scheduler;
    metrics_t metrics = {0};
    metric_source_t source = {0};
    
    char buffer[4096];

    if (metric_source_init(&source, pid) != 0) {
        fprintf(stderr, "Failed to initialize metric source\n");
        return 1;
    }

    if (procfs_read_comm(source.pid, source.process, sizeof(source.process)) != 0) {
        fprintf(stderr, "Failed to read process name\n");
        return 1;
    }

    printf("Host: %s\n", source.host);
    printf("Process: %s\n", source.process);
    printf("PID: %d\n", (int)source.pid);

    if (scheduler_init(&scheduler, interval_ms) != 0) {
        fprintf(stderr, "Failed to initialize scheduler\n");
        return 1;
    }

    if (metrics_init() != 0) {
        fprintf(stderr, "Failed to initialize metrics\n");
        return 1;
    }

    while (running) {

        metrics.valid = 0;

        // Collect metrics
        if (procfs_read_status(pid, &metrics) != 0) {
            return 1;
        }
        if (procfs_read_stat(pid, &metrics) != 0) {
            fprintf(stderr, "Failed to read process stat\n");
        }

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
        

        if (scheduler_wait_next(&scheduler) != 0) {
            return 1;
        }

        //printf("Overruns: %" PRIu64 ", missed: %" PRIu64 "\n", scheduler.overruns, scheduler.missed_cycles);
    }

    return 0;
}
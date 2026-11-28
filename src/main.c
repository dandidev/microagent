#include <stdio.h>
#include <unistd.h>
#include <inttypes.h>

#include "procfs.h"
#include "encoder.h"
#include "output.h"
#include "scheduler.h"

int main(void) {

    printf("MicroAgent started\n");
    printf("PID: %ld\n", (long)getpid());

    const uint32_t interval_ms = 1000;
    
    scheduler_t scheduler;
    procfs_status_t status;
    
    char buffer[2048];
    int running = 1;

    if (scheduler_init(&scheduler, interval_ms) != 0) {
        return 1;
    }

    while (running) {

        // Collect metrics
        if (procfs_read_status(getpid(), &status) != 0) {
            return 1;
        }

        // Encode metrics
        int length = encoder->encode(&status, buffer, sizeof(buffer));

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

        if (scheduler_wait_next(&scheduler) != 0) {
            return 1;
        }

        //printf("Overruns: %" PRIu64 ", missed: %" PRIu64 "\n", scheduler.overruns, scheduler.missed_cycles);
    }

    return 0;
}
#include <stdio.h>
#include <unistd.h>
#include <inttypes.h>

#include "procfs.h"
#include "encoder.h"
#include "output.h"

int main(void) {
    procfs_status_t status;
    char buffer[2048];

    printf("MicroAgent started\n");
    printf("PID: %ld\n", (long)getpid());

    if (procfs_read_status(getpid(), &status) != 0)
        return 1;

    printf("RSS: %" PRIu64 " bytes\n", status.vm_rss);
    printf("Threads: %" PRIu64 "\n", status.threads);
    printf("Valid: 0x%08" PRIx32 "\n", status.valid);
    printf("Struct size: %zu bytes\n", sizeof(status));

    //const char data[] = "microagent_rss_bytes 2007040\n";

    int length = encoder->encode(&status, buffer, sizeof(buffer));

    if (length > 0) {
        printf("Encoded metrics (%d bytes):\n", length);
        printf("%.*s", length, buffer);

        if (output->send(buffer, (size_t)length) == 0) {
            printf("Metrics sent successfully\n");
        } else {
            printf("Send failed\n");
        }

    } else {
        fprintf(stderr, "Encoding failed or no metrics\n");
    }

    return 0;
}
#include <stdio.h>
#include <unistd.h>
#include <inttypes.h>

#include "procfs.h"
#include "output.h"

int main(void)
{
    printf("MicroAgent started\n");
    printf("PID: %ld\n", (long)getpid());

    procfs_status_t status;

    if (procfs_read_status(getpid(), &status) != 0)
        return 1;

    printf("RSS: %" PRIu64 " bytes\n", status.vm_rss);
    printf("Threads: %" PRIu64 "\n", status.threads);
    printf("Valid: 0x%08" PRIx32 "\n", status.valid);
    printf("Struct size: %zu bytes\n", sizeof(status));

    const char data[] = "microagent_rss_bytes 2007040\n";

    if (output->send(data, sizeof(data) -1) == 0) {
        printf("Connected\n");
    } else {
        printf("Connection failed\n");
    }

    return 0;
}

#include <stdio.h>
#include <unistd.h>
#include <inttypes.h>

#include "procfs.h"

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

    return 0;
}

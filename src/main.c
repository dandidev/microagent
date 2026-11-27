#include <stdio.h>
#include <unistd.h>
#include <inttypes.h>

#include "procfs.h"

int main(void)
{
    printf("MicroAgent started\n");
    printf("PID: %ld\n", (long)getpid());

    uint64_t rss;

    if (procfs_read_rss(getpid(), &rss) != 0) {
        fprintf(stderr, "Cannot read RSS\n");
        return 1;
    }

    printf("RSS: %" PRIu64 " bytes\n", rss);

    return 0;
}

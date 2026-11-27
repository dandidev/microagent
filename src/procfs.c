#include "procfs.h"

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <inttypes.h>

int procfs_read_rss(pid_t pid, uint64_t *rss_bytes) {
    
    char path[128];
    char line[256];
    int result = -1;

    snprintf(path, sizeof(path), "/proc/%ld/status", (long)pid);
    printf("%s\n", path);

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        printf("fp is NULL");
        return -1;
    }
    
    while (fgets(line, sizeof(line), fp) != NULL) {
        //printf("%s", line);

        if (strncmp(line, "VmRSS:", 6) == 0) {
            
            uint64_t rss_kb;
            
            if (sscanf(line + 6, "%" SCNu64, &rss_kb) == 1) {
                *rss_bytes = rss_kb * 1024;
                result = 0;
            }
        }
    }

    if (fclose(fp) != 0) {
        printf("File close error");
    }

    return result;
}

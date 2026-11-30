#include "procfs.h"

#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include <unistd.h>

int procfs_read_comm(pid_t pid, char *buffer, size_t capacity) {
    char path[64];

    if (buffer == NULL || capacity < 2) {
        return -1;
    }

    snprintf(path, sizeof(path), "/proc/%d/comm", (int)pid);

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        return -1;
    }

    size_t length = fread(buffer, 1, capacity - 1, fp);
    int failed = ferror(fp) || !feof(fp);

    fclose(fp);

    if (length == 0 || failed) {
        return -1;
    }

    if (buffer[length - 1] == '\n') {
        length--;
    }

    buffer[length] = '\0';

    return 0;
}

int procfs_read_stat(pid_t pid, procfs_stat_t *stat) {
    if (pid <= 0 || stat == NULL) {
        return -1;
    }

    char path[128];
    char buffer[4096];

    int n = snprintf(path, sizeof(path), "/proc/%ld/stat", (long)pid);

    if (n < 0 || (size_t)n >= sizeof(path)) {
        return -1;
    }

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        return -1;
    }

    size_t length = fread(buffer, 1, sizeof(buffer) - 1, fp);
    int failed = ferror(fp) || !feof(fp);
    int close_error = fclose(fp);

    if (length == 0 || failed || close_error) {
        return -1;
    }

    buffer[length] = '\0';

    char *ptr = strrchr(buffer, ')');

    if (ptr == NULL || ptr[1] != ' ') {
        return -1;
    }

    ptr += 2;

    stat->state = *ptr;

    for (size_t position = 3; position < 22; position++) {
        while (*ptr != '\0' && *ptr != ' ') {
            ptr++;
        }

        while (*ptr == ' ') {
            ptr++;
        }

        if (*ptr == '\0') {
            return -1;
        }
    }

    return sscanf(ptr, "%" SCNu64, &stat->starttime) == 1 ? 0 : -1;
}
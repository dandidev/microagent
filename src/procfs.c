#include "procfs.h"

#include <stdio.h>
#include <string.h>
#include <inttypes.h>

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
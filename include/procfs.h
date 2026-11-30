#ifndef PROCFS_H
#define PROCFS_H

#include <stddef.h>
#include <sys/types.h>
#include <stdint.h>

typedef struct {
    char state;
    uint64_t starttime;
} procfs_stat_t;

int procfs_read_comm(pid_t pid, char *buffer, size_t capacity);
int procfs_read_stat(pid_t pid, procfs_stat_t *stat);

#endif
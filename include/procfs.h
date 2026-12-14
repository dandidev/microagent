#ifndef PROCFS_H
#define PROCFS_H

#include <stdbool.h>
#include <stddef.h>
#include <sys/types.h>
#include <stdint.h>

typedef struct {
    char state;
    uint64_t starttime;
#if WITH_STAT
    uint64_t minor_faults;
    uint64_t major_faults;
    uint64_t user_ticks;
    uint64_t system_ticks;
    bool metrics_valid;
#endif
} procfs_stat_t;

typedef enum {
    PROCFS_FORMAT_NUMBER,
    PROCFS_FORMAT_KB,
    PROCFS_FORMAT_FIELD
} procfs_format_t;

int procfs_read_comm(pid_t pid, char *buffer, size_t capacity);
int procfs_read_stat(pid_t pid, procfs_stat_t *stat);
int procfs_parse_u64(const char *text, procfs_format_t format, uint64_t *value);

#endif

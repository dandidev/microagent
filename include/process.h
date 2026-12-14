#ifndef PROCESS_H
#define PROCESS_H

#include <stdbool.h>
#include <stdint.h>
#include <sys/types.h>

#include "procfs.h"

typedef struct {
    pid_t pid;
    char name[256];
    uint64_t starttime;
    bool by_name;
} process_t;

// The validated opening observation for one collection cycle.
typedef struct {
    pid_t pid;
    procfs_stat_t stat;
} process_sample_t;

typedef enum {
    PROCESS_SAMPLE_READY,
    PROCESS_SAMPLE_UNAVAILABLE,
    PROCESS_SAMPLE_TERMINATED
} process_sample_result_t;

int process_init(process_t *process, pid_t pid, const char *name);
process_sample_result_t process_sample_begin(process_t *process, process_sample_t *sample);
bool process_sample_verify(const process_sample_t *sample);

#endif

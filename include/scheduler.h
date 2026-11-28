#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>
#include <time.h>

typedef struct {
    struct timespec next;
    uint32_t interval_ms;
    uint64_t overruns;
    uint64_t missed_cycles;
} scheduler_t;

int scheduler_init(scheduler_t *scheduler, uint32_t interval_ms);
int scheduler_wait_next(scheduler_t *scheduler);

#endif
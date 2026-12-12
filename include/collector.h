#ifndef COLLECTOR_H
#define COLLECTOR_H

#include "metrics.h"
#include "process.h"

typedef struct {
    const char *name;
    metric_group_t *group;
    int (*collect)(const process_sample_t *sample, metric_group_t *group);
} collector_t;

extern const collector_t *const collectors[];
extern const size_t collector_count;

#endif
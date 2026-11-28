#ifndef COLLECTOR_H
#define COLLECTOR_H

#include <sys/types.h>
#include "metrics.h"

typedef struct {
    const char *name;
    metric_group_t *group;
    int (*collect)(pid_t pid, metric_group_t *group);
} collector_t;

extern const collector_t *const collectors[];
extern const size_t collector_count;

#endif
#ifndef METRICS_H
#define METRICS_H

#include <stdint.h>
#include <sys/types.h>
#include <stddef.h>

#include "config.h"

typedef enum {
    METRIC_VALUE,
    METRIC_COUNTER
} metric_type_t;

typedef enum {
    METRIC_UNIT_NONE,
    METRIC_UNIT_KILOBYTES,
    METRIC_UNIT_TICKS
} metric_unit_t;

typedef struct {
    const char *name;
    metric_type_t type;
    metric_unit_t unit;
} metric_desc_t;

typedef struct {
    char hostname[256];
    char service[256];
    char instance[256];
    char process[256];
    pid_t pid;
} metric_source_t;

typedef struct {
    const metric_desc_t *defs;
    uint64_t *values;
    uint64_t valid;
    size_t count;
} metric_group_t;

int metrics_init(void);
int metrics_normalize(metric_group_t *group);
int metric_source_init(metric_source_t *source, const config_t *config);

#endif
#ifndef MICROAGENT_ENCODER_H
#define MICROAGENT_ENCODER_H

#include <stddef.h>
#include "metrics.h"

typedef struct {
    const char *name;
    size_t (*capacity)(const metric_group_t *const groups[], size_t group_count, const metric_source_t *source);
    int (*encode)(const metric_group_t *const groups[], size_t group_count, const metric_source_t *source, char *buffer, size_t capacity);
} encoder_t;

extern const encoder_t *encoder;

#endif
#ifndef MICROAGENT_ENCODER_H
#define MICROAGENT_ENCODER_H

#include <stddef.h>
#include "metrics.h"

typedef struct {
    const char *name;
    int (*encode)(const metrics_t *metrics, const metric_source_t *source, char *buffer, size_t capacity);
} encoder_t;

extern const encoder_t *encoder;

#endif
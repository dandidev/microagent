#ifndef MICROAGENT_ENCODER_H
#define MICROAGENT_ENCODER_H

#include <stddef.h>
#include "procfs.h"

typedef struct {
    const char *name;
    int (*encode)(const procfs_status_t *status, char *buffer, size_t capacity);
} encoder_t;

extern const encoder_t *encoder;

#endif
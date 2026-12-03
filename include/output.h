#ifndef MICROAGENT_OUTPUT_H
#define MICROAGENT_OUTPUT_H

#include <stddef.h>
#include <stdint.h>

#include "config.h"

typedef struct {
    const char *name;
    int (*init)(const config_t *config);
    int (*send)(const char *data, size_t length);
    void (*cleanup)(void);
} output_t;

extern const output_t *output;

const output_t *output_find(const char *name);
int output_select(const char *name);

#endif
#ifndef MICROAGENT_OUTPUT_H
#define MICROAGENT_OUTPUT_H

#include <stddef.h>

typedef struct {
    const char *name;
    int (*send)(const char *data, size_t length);
} output_t;

extern const output_t *output;

#endif

#ifndef MICROAGENT_OUTPUT_H
#define MICROAGENT_OUTPUT_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    const char *name;
    int (*init)(const char *host, uint16_t port, const char *path);
    int (*send)(const char *data, size_t length);
    void (*cleanup)(void);
} output_t;

extern const output_t *output;

#endif
#ifndef MICROAGENT_OUTPUT_H
#define MICROAGENT_OUTPUT_H

#include <stddef.h>

#include "config.h"

typedef enum {
    OUTPUT_PERIODIC,
    OUTPUT_REQUEST_DRIVEN
} output_trigger_t;

typedef struct {
    int (*init)(const config_t *config);
    int (*send)(const char *data, size_t length);
    void (*cleanup)(void);
} periodic_output_t;

enum {
    COLLECTION_ENCODING_FAILED = -1,
    COLLECTION_PROCESS_UNAVAILABLE = -2,
    COLLECTION_PROCESS_TERMINATED = -3,
    COLLECTION_FAILED = -4
};

// Positive results are encoded byte counts. Zero indicates an empty encoding.
typedef int (*output_collect_fn)(void *context, char *buffer, size_t capacity);
typedef int (*request_output_fn)(const config_t *config, char *buffer, size_t capacity,
                                 output_collect_fn collect, void *context);

typedef struct output {
    const char *name;
    const config_option_t *options;
    output_trigger_t trigger;
    union {
        periodic_output_t periodic;
        request_output_fn serve;
    } driver;
} output_t;

const output_t *const *output_enabled(void);
const output_t *output_default(void);
const output_t *output_find(const char *name);

#endif

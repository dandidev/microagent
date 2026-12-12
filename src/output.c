#include "output.h"

#include <string.h>

#if WITH_OUTPUT_HTTP_PUSH
#include "output_http_push.h"
#endif

#if WITH_OUTPUT_STDOUT
#include "output_stdout.h"
#endif

static const output_t *const outputs[] = {
#if WITH_OUTPUT_HTTP_PUSH
    &output_http_push,
#endif
#if WITH_OUTPUT_STDOUT
    &output_stdout,
#endif
    NULL
};

const output_t *output = NULL;

const output_t *output_find(const char *name) {
    if (name == NULL) {
        return NULL;
    }

    for (size_t i = 0; outputs[i] != NULL; i++) {
        if (strcmp(outputs[i]->name, name) == 0) {
            return outputs[i];
        }
    }

    return NULL;
}

int output_select(const char *name) {
    const output_t *selected = output_find(name);

    if (selected == NULL) {
        return -1;
    }

    output = selected;

    return 0;
}
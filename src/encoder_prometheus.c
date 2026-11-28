#include "encoder_prometheus.h"
#include "procfs.h"

#include <stdio.h>
#include <inttypes.h>

static int escape_label(const char *source, char *buffer, size_t capacity) {
    size_t used = 0;

    while (*source != '\0') {
        char c = *source++;

        if (c == '"' || c == '\\' || c == '\n') {
            if (capacity - used < 3) {
                return -1;
            }

            buffer[used++] = '\\';
            buffer[used++] = (c == '\n') ? 'n' : c;
        } else {
            if (capacity - used < 2) {
                return -1;
            }

            buffer[used++] = c;
        }
    }

    if (used >= capacity) {
        return -1;
    }

    buffer[used] = '\0';

    return 0;
}

static int prometheus_encode(const metric_group_t *const groups[], size_t group_count, const metric_source_t *source, char *buffer, size_t capacity) {
    size_t used = 0;
    char labels[1100];
    char host[sizeof(source->host) * 2];
    char process[sizeof(source->process) * 2];

    if (escape_label(source->host, host, sizeof(host)) != 0 ||
        escape_label(source->process, process, sizeof(process)) != 0) {
        return -1;
    }

    int label_length = snprintf(labels, sizeof(labels), "{host=\"%s\",process=\"%s\",pid=\"%d\"}", source->host, source->process, (int)source->pid);

    if (label_length < 0 ||
        (size_t)label_length >= sizeof(labels)) {
        return -1;
    }

    for (size_t g = 0; g < group_count; g++) {
        const metric_group_t *group = groups[g];

        for (size_t i = 0; i < group->count; i++) {
            if (group->valid & (1ULL << i)) {
                const metric_desc_t *desc = &group->defs[i];
                uint64_t value = group->values[i];

                int n;

                if (desc->unit == METRIC_UNIT_TICKS) {
                    n = snprintf(
                        buffer + used,
                        capacity - used,
                        "microagent_%s%s %" PRIu64 ".%09" PRIu64 "\n",
                        desc->name,
                        labels,
                        (uint64_t)(value / 1000000000ULL),
                        (uint64_t)(value % 1000000000ULL)
                    );
                } else {
                    n = snprintf(
                        buffer + used,
                        capacity - used,
                        "microagent_%s%s %" PRIu64 "\n",
                        desc->name,
                        labels,
                        value
                    );
                }

                if (n < 0 || (size_t)n >= capacity - used) {
                    return -1;
                }

                used += (size_t)n;
            }
        }
    }

    return (int)used;
}

const encoder_t encoder_prometheus = {
    .name = "prometheus",
    .encode = prometheus_encode
};
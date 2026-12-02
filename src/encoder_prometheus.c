#include "encoder_prometheus.h"
#include "log.h"

#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <limits.h>

static size_t escaped_length(const char *source) {
    size_t length = 0;

    while (*source != '\0') {
        char c = *source++;

        if (c == '"' || c == '\\' || c == '\n') {
            length += 2;
        } else {
            length++;
        }
    }

    return length;
}

static size_t prometheus_capacity(const metric_group_t *const groups[], size_t group_count, const metric_source_t *source) {
    if (source->pid < 0) {
        log_error("Invalid PID");
        return 0;
    }

    size_t label_length = sizeof("{host=\"\",process=\"\",pid=\"\"}") - 1;

    label_length += escaped_length(source->hostname);
    label_length += escaped_length(source->process);
    label_length += 10;

    if (source->service[0] != '\0') {
        label_length += sizeof(",service=\"\"") - 1;
        label_length += escaped_length(source->service);
    }

    if (source->instance[0] != '\0') {
        label_length += sizeof(",instance=\"\"") - 1;
        label_length += escaped_length(source->instance);
    }

    size_t capacity = 1;

    for (size_t g = 0; g < group_count; g++) {
        const metric_group_t *group = groups[g];

        for (size_t i = 0; i < group->count; i++) {
            const metric_desc_t *desc = &group->defs[i];

            size_t value_length = desc->unit == METRIC_UNIT_TICKS ? 21 : 20;
            size_t name_length = strlen(desc->name);
            size_t line_length = sizeof("microagent_") - 1 + label_length + value_length + 2;

            if (name_length > INT_MAX - line_length) {
                return 0;
            }

            line_length += name_length;

            if (line_length > INT_MAX - capacity) {
                return 0;
            }

            capacity += line_length;
        }
    }

    return capacity;
}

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
    if (source->pid < 0) {
        log_error("Invalid PID");
        return -1;
    }

    size_t used = 0;


    if (buffer == NULL || capacity == 0) {
        return -1;
    }

    buffer[0] = '\0';

    char labels[2200];
    char host[sizeof(source->hostname) * 2];
    char process[sizeof(source->process) * 2];
    char service[sizeof(source->service) * 2];
    char instance[sizeof(source->instance) * 2];

    if (escape_label(source->hostname, host, sizeof(host)) != 0 ||
        escape_label(source->process, process, sizeof(process)) != 0 ||
        escape_label(source->service, service, sizeof(service)) != 0 ||
        escape_label(source->instance, instance, sizeof(instance)) != 0) {
        return -1;
    }

    int label_length = snprintf(labels, sizeof(labels), "{host=\"%s\",process=\"%s\",pid=\"%ld\"", host, process, (long)source->pid);

    if (label_length < 0 || (size_t)label_length >= sizeof(labels)) {
        return -1;
    }

    size_t label_used = (size_t)label_length;

    if (service[0] != '\0') {
        int n = snprintf(labels + label_used, sizeof(labels) - label_used, ",service=\"%s\"", service);

        if (n < 0 || (size_t)n >= sizeof(labels) - label_used) {
            return -1;
        }

        label_used += (size_t)n;
    }

    if (instance[0] != '\0') {
        int n = snprintf(labels + label_used, sizeof(labels) - label_used, ",instance=\"%s\"", instance);

        if (n < 0 || (size_t)n >= sizeof(labels) - label_used) {
            return -1;
        }

        label_used += (size_t)n;
    }

    if (sizeof(labels) - label_used < 2) {
        return -1;
    }

    labels[label_used++] = '}';
    labels[label_used] = '\0';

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
    .capacity = prometheus_capacity,
    .encode = prometheus_encode
};
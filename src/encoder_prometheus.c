#include "encoder_prometheus.h"
#include "log.h"

#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <limits.h>

static char escape_code(char c) {
    switch (c) {
        case '\\':
        case '"':
            return c;
        case '\n':
            return 'n';
        default:
            return '\0';
    }
}

static size_t escaped_length(const char *source) {
    size_t length = 0;

    while (*source != '\0') {
        length += escape_code(*source++) != '\0' ? 2 : 1;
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

static int append_label(char *labels, size_t capacity, size_t *used, const char *prefix, const char *value) {
    size_t remaining = capacity - *used;
    size_t prefix_length = strlen(prefix);

    // Keep room for the closing quote and the terminating NUL.
    if (remaining < 2 || prefix_length > remaining - 2) {
        return -1;
    }

    char *out = labels + *used;
    memcpy(out, prefix, prefix_length);
    out += prefix_length;
    remaining -= prefix_length;

    while (*value != '\0') {
        char c = *value++;
        char escaped = escape_code(c);
        size_t width = escaped == '\0' ? 1 : 2;

        if (remaining < width + 2) {
            return -1;
        }
        if (escaped != '\0') {
            *out++ = '\\';
            c = escaped;
        }
        *out++ = c;
        remaining -= width;
    }

    *out++ = '"';
    *out = '\0';
    *used = (size_t)(out - labels);
    return 0;
}

static int build_labels(const metric_source_t *source, char *labels, size_t capacity) {
    size_t used = 0;

    if (append_label(labels, capacity, &used, "{host=\"", source->hostname) != 0 ||
        append_label(labels, capacity, &used, ",process=\"", source->process) != 0) {
        return -1;
    }

    int n = snprintf(labels + used, capacity - used, ",pid=\"%ld\"", (long)source->pid);
    if (n < 0 || (size_t)n >= capacity - used) {
        return -1;
    }
    used += (size_t)n;

    if (source->service[0] != '\0' && append_label(labels, capacity, &used, ",service=\"", source->service) != 0) {
        return -1;
    }
    if (source->instance[0] != '\0' && append_label(labels, capacity, &used, ",instance=\"", source->instance) != 0) {
        return -1;
    }
    if (capacity - used < 2) {
        return -1;
    }

    labels[used++] = '}';
    labels[used] = '\0';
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
    if (build_labels(source, labels, sizeof(labels)) != 0) {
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
    .capacity = prometheus_capacity,
    .encode = prometheus_encode
};
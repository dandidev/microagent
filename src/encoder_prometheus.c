#include "encoder_prometheus.h"
#include "procfs.h"

#include <stdio.h>
#include <inttypes.h>

static int prometheus_encode(const metrics_t *metrics, char *buffer, size_t capacity) {
    size_t used = 0;

    for (size_t i = 0; i < METRIC_COUNT; i++) {
        if (metrics->valid & (1ULL << i)) {
            const metric_desc_t *desc = &metric_defs[i];
            uint64_t value = metrics->values[i];

            int n;

            if (desc->unit == METRIC_UNIT_TICKS) {
                n = snprintf(buffer + used, capacity - used, "microagent_%s %" PRIu64 ".%09" PRIu64 "\n", desc->name, 
                    (uint64_t)(value / 1000000000ULL), (uint64_t)(value % 1000000000ULL));
            } else {
                n = snprintf(buffer + used, capacity - used, "microagent_%s %" PRIu64 "\n", desc->name, value);
            }

            if (n < 0 || (size_t)n >= capacity - used) {
                return -1;
            }

            used += (size_t)n;
        }
    }

    return (int)used;
}

const encoder_t encoder_prometheus = {
    .name = "prometheus",
    .encode = prometheus_encode
};
#include "encoder_prometheus.h"
#include "procfs.h"

#include <stdio.h>
#include <inttypes.h>

static int prometheus_encode(const procfs_status_t *status, char *buffer, size_t capacity) {
    size_t used = 0;

    for (size_t i = 0; i < field_count; i++) {

        if (status->valid & (1u << i)) {

            const uint64_t *target = (const uint64_t *) ((const unsigned char *)status + fields[i].struct_offset);

            int n = snprintf(buffer + used, capacity - used, "microagent_%s %" PRIu64 "\n", fields[i].metric_name, *target);

            if (n < 0 || (size_t)n >= capacity - used) {
                return -1;
            }

            used += n;
        }
    }

    return (int)used;
}

const encoder_t encoder_prometheus = {
    .name = "prometheus",
    .encode = prometheus_encode
};
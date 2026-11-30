#include <unistd.h>
#include <stddef.h>
#include <string.h>

#include "metrics.h"

static long ticks_per_second;

int metrics_init(void) {
    ticks_per_second = sysconf(_SC_CLK_TCK);

    if (ticks_per_second <= 0) {
        return -1;
    }

    return 0;
}

int metrics_normalize(metric_group_t *group) {
    if (group == NULL) {
        return -1;
    }

    for (size_t i = 0; i < group->count; i++) {
        if (group->valid & (1ULL << i)) {
            uint64_t value = group->values[i];

            switch (group->defs[i].unit) {
                case METRIC_UNIT_KILOBYTES:
                    if (value > UINT64_MAX / 1024ULL) {
                        return -1;
                    }

                    value *= 1024ULL;
                    break;

                case METRIC_UNIT_TICKS:
                    if (ticks_per_second <= 0 ||
                        value > UINT64_MAX / 1000000000ULL) {
                        return -1;
                    }

                    value = value * 1000000000ULL / ticks_per_second;
                    break;

                case METRIC_UNIT_NONE:
                    break;
            }

            group->values[i] = value;
        }
    }

    return 0;
}

int metric_source_init(metric_source_t *source, const config_t *config) {
    if (source == NULL || config == NULL || config->pid < 0) {
        return -1;
    }

    *source = (metric_source_t){0};

    strcpy(source->hostname, config->hostname);
    strcpy(source->service, config->service);
    strcpy(source->instance, config->instance);

    source->pid = config->pid;

    return 0;
}
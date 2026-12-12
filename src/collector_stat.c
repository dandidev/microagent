#include "collector_stat.h"

enum {
    STAT_MINOR_FAULTS,
    STAT_MAJOR_FAULTS,
    STAT_CPU_USER,
    STAT_CPU_SYSTEM,
    STAT_PROCESS_START,
    STAT_GROUP_COUNT
};

_Static_assert(STAT_GROUP_COUNT < 64, "Stat metric count exceeds validity mask capacity");

static const metric_desc_t stat_metric_defs[STAT_GROUP_COUNT] = {
    [STAT_MINOR_FAULTS] = {"minor_page_faults_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [STAT_MAJOR_FAULTS] = {"major_page_faults_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [STAT_CPU_USER] = {"cpu_user_seconds_total", METRIC_COUNTER, METRIC_UNIT_TICKS},
    [STAT_CPU_SYSTEM] = {"cpu_system_seconds_total", METRIC_COUNTER, METRIC_UNIT_TICKS},
    [STAT_PROCESS_START] = {"process_start_seconds", METRIC_VALUE, METRIC_UNIT_TICKS}
};

static uint64_t stat_values[STAT_GROUP_COUNT];

static metric_group_t stat_group = {
    .defs = stat_metric_defs,
    .values = stat_values,
    .valid = 0,
    .count = STAT_GROUP_COUNT
};

static int stat_collect(const process_sample_t *sample, metric_group_t *group) {
    const procfs_stat_t *stat = &sample->stat;

    group->valid = 0;
    if (!stat->metrics_valid) {
        return -1;
    }

    group->values[STAT_MINOR_FAULTS] = stat->minor_faults;
    group->values[STAT_MAJOR_FAULTS] = stat->major_faults;
    group->values[STAT_CPU_USER] = stat->user_ticks;
    group->values[STAT_CPU_SYSTEM] = stat->system_ticks;
    group->values[STAT_PROCESS_START] = stat->starttime;
    group->valid = (UINT64_C(1) << STAT_GROUP_COUNT) - 1;
    return 0;
}

const collector_t collector_stat = {
    .name = "stat",
    .group = &stat_group,
    .collect = stat_collect
};
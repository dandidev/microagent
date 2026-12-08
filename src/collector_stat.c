#include "collector_stat.h"
#include "procfs.h"

#include <stdio.h>
#include <string.h>

typedef enum {
    METRIC_MINOR_FAULTS,
    METRIC_MAJOR_FAULTS,
    METRIC_CPU_USER,
    METRIC_CPU_SYSTEM,
    METRIC_PROCESS_START,

    STAT_METRIC_COUNT
} stat_metric_id_t;

_Static_assert(STAT_METRIC_COUNT <= 64, "Stat metric count exceeds validity mask capacity");

typedef struct {
    size_t position;
    stat_metric_id_t metric_id;
} field_desc_t;

static const field_desc_t fields[] = {
    {10, METRIC_MINOR_FAULTS},
    {12, METRIC_MAJOR_FAULTS},
    {14, METRIC_CPU_USER},
    {15, METRIC_CPU_SYSTEM},
    {22, METRIC_PROCESS_START}
};

static const size_t field_count = sizeof(fields) / sizeof(fields[0]);

static const metric_desc_t stat_metric_defs[STAT_METRIC_COUNT] = {
    [METRIC_MINOR_FAULTS] = {"minor_page_faults_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_MAJOR_FAULTS] = {"major_page_faults_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_CPU_USER] = {"cpu_user_seconds_total", METRIC_COUNTER, METRIC_UNIT_TICKS},
    [METRIC_CPU_SYSTEM] = {"cpu_system_seconds_total", METRIC_COUNTER, METRIC_UNIT_TICKS},
    [METRIC_PROCESS_START] = {"process_start_seconds", METRIC_VALUE, METRIC_UNIT_TICKS}
};

static uint64_t stat_values[STAT_METRIC_COUNT];

static metric_group_t stat_group = {
    .defs = stat_metric_defs,
    .values = stat_values,
    .valid = 0,
    .count = STAT_METRIC_COUNT
};

static int stat_collect(pid_t pid, metric_group_t *group) {
    if (group == NULL) {
        return -1;
    }

    group->valid = 0;

    if (pid <= 0) {
        return -1;
    }

    char path[128];
    char buffer[4096];

    int n = snprintf(path, sizeof(path), "/proc/%ld/stat", (long)pid);

    if (n < 0 || (size_t)n >= sizeof(path)) {
        return -1;
    }

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        return -1;
    }

    size_t length = fread(buffer, 1, sizeof(buffer) - 1, fp);
    int failed = ferror(fp) || !feof(fp);

    int close_error = fclose(fp);

    if (length == 0 || failed || close_error) {
        return -1;
    }

    buffer[length] = '\0';

    char *ptr = strrchr(buffer, ')');

    if (ptr == NULL || ptr[1] != ' ') {
        return -1;
    }

    ptr += 2;

    size_t position = 3;
    size_t next = 0;

    while (*ptr != '\0' && next < field_count) {
        if (position == fields[next].position) {
            uint64_t value;

            if (procfs_parse_u64(ptr, PROCFS_FORMAT_FIELD, &value) != 0) {
                return -1;
            }

            stat_metric_id_t id = fields[next].metric_id;

            group->values[id] = value;
            group->valid |= (1ULL << id);

            next++;
        }

        while (*ptr != '\0' && *ptr != ' ') {
            ptr++;
        }

        while (*ptr == ' ') {
            ptr++;
        }

        position++;
    }

    return next == field_count ? 0 : -1;
}

const collector_t collector_stat = {
    .name = "stat",
    .group = &stat_group,
    .collect = stat_collect
};
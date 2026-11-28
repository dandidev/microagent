#include "procfs.h"

#include <stdio.h>
#include <string.h>
#include <inttypes.h>

const field_desc_t fields[] = {
    {"FDSize:", 7, METRIC_FD_SIZE},
    {"VmPeak:", 7, METRIC_VM_PEAK},
    {"VmSize:", 7, METRIC_VM_SIZE},
    {"VmLck:", 6, METRIC_VM_LCK},
    {"VmPin:", 6, METRIC_VM_PIN},
    {"VmHWM:", 6, METRIC_VM_HWM},
    {"VmRSS:", 6, METRIC_VM_RSS},
    {"RssAnon:", 8, METRIC_RSS_ANON},
    {"RssFile:", 8, METRIC_RSS_FILE},
    {"RssShmem:", 9, METRIC_RSS_SHMEM},
    {"VmData:", 7, METRIC_VM_DATA},
    {"VmStk:", 6, METRIC_VM_STK},
    {"VmExe:", 6, METRIC_VM_EXE},
    {"VmLib:", 6, METRIC_VM_LIB},
    {"VmPTE:", 6, METRIC_VM_PTE},
    {"VmSwap:", 7, METRIC_VM_SWAP},
    {"HugetlbPages:", 13, METRIC_HUGETLB},
    {"Threads:", 8, METRIC_THREADS},
    {"voluntary_ctxt_switches:", 24, METRIC_VOLUNTARY_CTXT_SWITCHES},
    {"nonvoluntary_ctxt_switches:", 27, METRIC_NONVOLUNTARY_CTXT_SWITCHES}
};

const size_t field_count = sizeof(fields) / sizeof(fields[0]);

static const stat_field_desc_t stat_fields[] = {
    {10, METRIC_MINOR_FAULTS},
    {12, METRIC_MAJOR_FAULTS},
    {14, METRIC_CPU_USER},
    {15, METRIC_CPU_SYSTEM},
    {22, METRIC_PROCESS_START}
};

static const size_t stat_field_count = sizeof(stat_fields) / sizeof(stat_fields[0]);

int procfs_read_status(pid_t pid, metrics_t *metrics)
{
    if (pid <= 0 || metrics == NULL)
        return -1;

    *metrics = (metrics_t){0};

    char path[128];
    char line[256];
    uint64_t value;
    size_t next = 0;

    int n = snprintf(path, sizeof(path), "/proc/%ld/status", (long)pid);

    if (n < 0 || (size_t)n >= sizeof(path)) {
        return -1;
    }

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        return -1;
    }

    while (next < field_count && fgets(line, sizeof(line), fp)) {

        size_t i = next;

        while (i < field_count && strncmp(line, fields[i].name, fields[i].length) != 0) {
            i++;
        }

        if (i < field_count) {

            if (sscanf(line + fields[i].length, "%" SCNu64, &value) == 1) {
                metric_id_t id = fields[i].metric_id;
                metrics->values[id] = value;
                metrics->valid |= (1ULL << id);
            }

            next = i + 1;
        }
    }

    int read_error = ferror(fp);
    int close_error = fclose(fp);

    return (!read_error && !close_error && metrics->valid) ? 0 : -1;
}

int procfs_read_stat(pid_t pid, metrics_t *metrics) {
    char path[64];
    char buffer[4096];

    snprintf(path, sizeof(path), "/proc/%d/stat", (int)pid);

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        return -1;
    }

    size_t length = fread(buffer, 1, sizeof(buffer) - 1, fp);
    int failed = ferror(fp) || !feof(fp);

    fclose(fp);

    if (length == 0 || failed) {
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

    // Parse fields
    while (*ptr != '\0' && next < stat_field_count) {
        if (position == stat_fields[next].position) {
            uint64_t value;

            if (sscanf(ptr, "%" SCNu64, &value) != 1) {
                return -1;
            }

            metric_id_t id = stat_fields[next].metric_id;

            metrics->values[id] = value;
            metrics->valid |= (1ULL << id);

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

    return next == stat_field_count ? 0 : -1;
}

int procfs_read_comm(pid_t pid, char *buffer, size_t capacity) {
    char path[64];

    if (buffer == NULL || capacity < 2) {
        return -1;
    }

    snprintf(path, sizeof(path), "/proc/%d/comm", (int)pid);

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        return -1;
    }

    size_t length = fread(buffer, 1, capacity - 1, fp);
    int failed = ferror(fp) || !feof(fp);

    fclose(fp);

    if (length == 0 || failed) {
        return -1;
    }

    if (buffer[length - 1] == '\n') {
        length--;
    }

    buffer[length] = '\0';

    return 0;
}
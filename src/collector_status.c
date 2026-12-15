#include "collector_status.h"
#include "procfs.h"
#include "log.h"

#include <stdio.h>
#include <string.h>
#include <errno.h>

typedef enum {
    METRIC_FD_SIZE,
    METRIC_VM_PEAK,
    METRIC_VM_SIZE,
    METRIC_VM_LCK,
    METRIC_VM_PIN,
    METRIC_VM_HWM,
    METRIC_VM_RSS,
    METRIC_RSS_ANON,
    METRIC_RSS_FILE,
    METRIC_RSS_SHMEM,
    METRIC_VM_DATA,
    METRIC_VM_STK,
    METRIC_VM_EXE,
    METRIC_VM_LIB,
    METRIC_VM_PTE,
    METRIC_VM_SWAP,
    METRIC_HUGETLB,
    METRIC_THREADS,
    METRIC_VOLUNTARY_CTXT_SWITCHES,
    METRIC_NONVOLUNTARY_CTXT_SWITCHES,

    STATUS_METRIC_COUNT
} status_metric_id_t;

_Static_assert(STATUS_METRIC_COUNT <= 64, "Status metric count exceeds validity mask capacity");

typedef struct {
    const char *name;
    size_t length;
    status_metric_id_t metric_id;
} field_desc_t;

static const field_desc_t fields[] = {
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

static const size_t field_count = sizeof(fields) / sizeof(fields[0]);

static const metric_desc_t status_metric_defs[STATUS_METRIC_COUNT] = {
    [METRIC_FD_SIZE] = {"fd_size", METRIC_VALUE, METRIC_UNIT_NONE},
    [METRIC_VM_PEAK] = {"vm_peak_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_SIZE] = {"vm_size_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_LCK] = {"vm_lck_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_PIN] = {"vm_pin_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_HWM] = {"vm_hwm_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_RSS] = {"vm_rss_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_RSS_ANON] = {"rss_anon_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_RSS_FILE] = {"rss_file_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_RSS_SHMEM] = {"rss_shmem_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_DATA] = {"vm_data_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_STK] = {"vm_stk_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_EXE] = {"vm_exe_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_LIB] = {"vm_lib_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_PTE] = {"vm_pte_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_SWAP] = {"vm_swap_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_HUGETLB] = {"hugetlb_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_THREADS] = {"threads", METRIC_VALUE, METRIC_UNIT_NONE},
    [METRIC_VOLUNTARY_CTXT_SWITCHES] = {"voluntary_context_switches", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_NONVOLUNTARY_CTXT_SWITCHES] = {"nonvoluntary_context_switches", METRIC_COUNTER, METRIC_UNIT_NONE}
};

static uint64_t status_values[STATUS_METRIC_COUNT];

static metric_group_t status_group = {
    .defs = status_metric_defs,
    .values = status_values,
    .valid = 0,
    .count = STATUS_METRIC_COUNT
};

static int status_collect(const process_sample_t *sample, metric_group_t *group) {
    pid_t pid = sample->pid;
    if (group == NULL) {
        return -1;
    }

    group->valid = 0;

    if (pid <= 0) {
        return -1;
    }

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
        int err = errno;
        log_warn("Cannot open %s: %s (errno=%d)", path, strerror(err), err);
        return -1;
    }

    while (next < field_count && fgets(line, sizeof(line), fp)) {
        size_t i = next;

        while (i < field_count && strncmp(line, fields[i].name, fields[i].length) != 0) {
            i++;
        }

        if (i < field_count) {
            status_metric_id_t id = fields[i].metric_id;

            procfs_format_t format = status_metric_defs[id].unit == METRIC_UNIT_KILOBYTES
                ? PROCFS_FORMAT_KB
                : PROCFS_FORMAT_NUMBER;

            if (procfs_parse_u64(line + fields[i].length, format, &value) == 0) {
                group->values[id] = value;
                group->valid |= (1ULL << id);
            }

            next = i + 1;
        }
    }

    int read_error = ferror(fp);
    int read_errno = read_error ? errno : 0;
    int close_error = fclose(fp);

    if (read_error) {
        log_warn("Cannot read %s: %s (errno=%d)", path, strerror(read_errno), read_errno);
        return -1;
    }

    if (close_error) {
        int err = errno;
        log_warn("Cannot close %s: %s (errno=%d)", path, strerror(err), err);
        return -1;
    }

    if (!group->valid) {
        log_warn("No valid metrics in %s", path);
        return -1;
    }

    return 0;
}

const collector_t collector_status = {
    .name = "status",
    .group = &status_group,
    .collect = status_collect
};
#include "collector_io.h"
#include "procfs.h"
#include "log.h"

#include <stdio.h>
#include <string.h>
#include <errno.h>

typedef enum {
    METRIC_IO_RCHAR,
    METRIC_IO_WCHAR,
    METRIC_IO_SYSCR,
    METRIC_IO_SYSCW,
    METRIC_IO_READ_BYTES,
    METRIC_IO_WRITE_BYTES,
    METRIC_IO_CANCELLED_WRITE_BYTES,

    IO_METRIC_COUNT
} io_metric_id_t;

_Static_assert(IO_METRIC_COUNT <= 64, "IO metric count exceeds validity mask capacity");

typedef struct {
    const char *name;
    size_t length;
    io_metric_id_t metric_id;
} field_desc_t;

static const field_desc_t fields[] = {
    {"rchar:", 6, METRIC_IO_RCHAR},
    {"wchar:", 6, METRIC_IO_WCHAR},
    {"syscr:", 6, METRIC_IO_SYSCR},
    {"syscw:", 6, METRIC_IO_SYSCW},
    {"read_bytes:", 11, METRIC_IO_READ_BYTES},
    {"write_bytes:", 12, METRIC_IO_WRITE_BYTES},
    {"cancelled_write_bytes:", 22, METRIC_IO_CANCELLED_WRITE_BYTES}
};

static const size_t field_count = sizeof(fields) / sizeof(fields[0]);

static const metric_desc_t io_metric_defs[IO_METRIC_COUNT] = {
    [METRIC_IO_RCHAR] = {"io_rchar_bytes_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_IO_WCHAR] = {"io_wchar_bytes_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_IO_SYSCR] = {"io_read_syscalls_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_IO_SYSCW] = {"io_write_syscalls_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_IO_READ_BYTES] = {"io_read_bytes_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_IO_WRITE_BYTES] = {"io_write_bytes_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_IO_CANCELLED_WRITE_BYTES] = {"io_cancelled_write_bytes_total", METRIC_COUNTER, METRIC_UNIT_NONE}
};

static uint64_t io_values[IO_METRIC_COUNT];

static metric_group_t io_group = {
    .defs = io_metric_defs,
    .values = io_values,
    .valid = 0,
    .count = IO_METRIC_COUNT
};

static int io_collect(const process_sample_t *sample, metric_group_t *group) {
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

    int n = snprintf(path, sizeof(path), "/proc/%ld/io", (long)pid);

    if (n < 0 || (size_t)n >= sizeof(path)) {
        return -1;
    }

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        int err = errno;
        log_warn("Cannot open %s: %s (errno=%d)", path, strerror(err), err);
        return -1;
    }

    while (next < field_count && fgets(line, sizeof(line), fp) != NULL) {
        size_t i = next;

        while (i < field_count && strncmp(line, fields[i].name, fields[i].length) != 0) {
            i++;
        }

        if (i < field_count) {
            if (procfs_parse_u64(line + fields[i].length, PROCFS_FORMAT_NUMBER, &value) == 0) {
                io_metric_id_t id = fields[i].metric_id;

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

const collector_t collector_io = {
    .name = "io",
    .group = &io_group,
    .collect = io_collect
};
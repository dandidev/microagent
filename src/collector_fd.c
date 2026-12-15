#include "collector_fd.h"
#include "log.h"

#include <stdio.h>
#include <dirent.h>
#include <errno.h>
#include <unistd.h>
#include <string.h>

typedef enum {
    METRIC_FD_OPEN,

    FD_METRIC_COUNT
} fd_metric_id_t;

_Static_assert(FD_METRIC_COUNT <= 64, "FD metric count exceeds validity mask capacity");

static const metric_desc_t fd_metric_defs[FD_METRIC_COUNT] = {
    [METRIC_FD_OPEN] = {"fd_open", METRIC_VALUE, METRIC_UNIT_NONE}
};

static uint64_t fd_values[FD_METRIC_COUNT];

static metric_group_t fd_group = {
    .defs = fd_metric_defs,
    .values = fd_values,
    .valid = 0,
    .count = FD_METRIC_COUNT
};

static int fd_collect(const process_sample_t *sample, metric_group_t *group) {
    pid_t pid = sample->pid;
    if (group == NULL) {
        return -1;
    }

    group->valid = 0;

    if (pid <= 0) {
        return -1;
    }

    char path[128];

    int n = snprintf(path, sizeof(path), "/proc/%ld/fd", (long)pid);

    if (n < 0 || (size_t)n >= sizeof(path)) {
        return -1;
    }

    DIR *dir = opendir(path);

    if (dir == NULL) {
        int err = errno;
        log_warn("Cannot open %s: %s (errno=%d)", path, strerror(err), err);
        return -1;
    }

    uint64_t count = 0;
    struct dirent *entry;

    errno = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.') {
            count++;
        }
    }

    int read_error = errno;
    int close_error = closedir(dir);

    if (read_error) {
        log_warn("Cannot read %s: %s (errno=%d)", path, strerror(read_error), read_error);
        return -1;
    }

    if (close_error) {
        int err = errno;
        log_warn("Cannot close %s: %s (errno=%d)", path, strerror(err), err);
        return -1;
    }

    // Exclude the directory descriptor during self-monitoring
    if (pid == getpid() && count > 0) {
        count--;
    }

    group->values[METRIC_FD_OPEN] = count;
    group->valid |= (1ULL << METRIC_FD_OPEN);

    return 0;
}

const collector_t collector_fd = {
    .name = "fd",
    .group = &fd_group,
    .collect = fd_collect
};
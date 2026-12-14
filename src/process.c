#include "process.h"
#include "procfs.h"
#include "log.h"

#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

static bool multiple_matches = false;

static bool read_live_stat(pid_t pid, procfs_stat_t *stat) {
    return procfs_read_stat(pid, stat) == 0 &&
           stat->state != 'Z' && stat->state != 'X' && stat->state != 'x';
}

bool process_sample_verify(const process_sample_t *sample) {
    procfs_stat_t stat;
    return read_live_stat(sample->pid, &stat) && stat.starttime == sample->stat.starttime;
}

int process_init(process_t *process, pid_t pid, const char *name) {
    if (process == NULL || name == NULL) {
        return -1;
    }

    *process = (process_t){0};
    multiple_matches = false;

    if (name[0] != '\0') {
        size_t length = strlen(name);

        if (length >= sizeof(process->name)) {
            return -1;
        }

        memcpy(process->name, name, length + 1);
        process->by_name = true;

        return 0;
    }

    if (pid <= 0) {
        return -1;
    }

    process->pid = pid;

    process_sample_t sample = {.pid = pid};

    if (!read_live_stat(pid, &sample.stat) ||
        procfs_read_comm(pid, process->name, sizeof(process->name)) != 0 ||
        !process_sample_verify(&sample)) {
        return -1;
    }

    process->starttime = sample.stat.starttime;
    return 0;
}

static bool verify_named_process(pid_t pid, const char *target_name, procfs_stat_t *stat) {
    char name[256];
    procfs_stat_t before;
    procfs_stat_t after;

    if (!read_live_stat(pid, &before) ||
        procfs_read_comm(pid, name, sizeof(name)) != 0 ||
        strcmp(name, target_name) != 0 ||
        !read_live_stat(pid, &after) ||
        before.starttime != after.starttime) {
        return false;
    }

    *stat = after;
    return true;
}

static int process_discover(process_t *process, process_sample_t *sample) {
    DIR *dir = opendir("/proc");

    if (dir == NULL) {
        return -1;
    }

    process_sample_t found;
    size_t matches = 0;
    int read_error = 0;
    char name[256];

    while (matches < 2) {
        errno = 0;
        struct dirent *entry = readdir(dir);

        if (entry == NULL) {
            read_error = errno;
            break;
        }

        char *end;

        errno = 0;
        long pid = strtol(entry->d_name, &end, 10);

        if (errno == 0 && end != entry->d_name &&
            *end == '\0' && pid > 0 && pid <= INT_MAX &&
            procfs_read_comm((pid_t)pid, name, sizeof(name)) == 0 &&
            strcmp(name, process->name) == 0 &&
            verify_named_process((pid_t)pid, process->name, &found.stat)) {
            found.pid = (pid_t)pid;
            matches++;
        }
    }

    int close_error = closedir(dir);

    if (read_error || close_error) {
        return -1;
    }

    if (matches > 1) {
        if (!multiple_matches) {
            log_warn("Multiple matching processes found for '%s'", process->name);
            multiple_matches = true;
        }

        return -1;
    }

    multiple_matches = false;

    if (matches == 0) {
        return -1;
    }

    process->pid = found.pid;
    process->starttime = found.stat.starttime;
    *sample = found;

    return 0;
}

process_sample_result_t process_sample_begin(process_t *process, process_sample_t *sample) {
    if (read_live_stat(process->pid, &sample->stat) && sample->stat.starttime == process->starttime) {
        sample->pid = process->pid;
        return PROCESS_SAMPLE_READY;
    }

    if (process->pid > 0) {
        log_warn("Process lost: PID %ld", (long)process->pid);
    }

    if (!process->by_name) {
        log_info("Process terminated");
        return PROCESS_SAMPLE_TERMINATED;
    }

    process->pid = 0;
    if (process_discover(process, sample) != 0) {
        return PROCESS_SAMPLE_UNAVAILABLE;
    }

    log_info("Process discovered: %s (PID: %ld)", process->name, (long)sample->pid);
    return PROCESS_SAMPLE_READY;
}

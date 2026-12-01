#include "process.h"
#include "procfs.h"
#include "log.h"

#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

static bool multiple_matches = false;

static bool process_state_is_alive(char state) {
    return state != 'Z' && state != 'X' && state != 'x';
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

    procfs_stat_t stat;

    if (procfs_read_stat(pid, &stat) != 0) {
        return -1;
    }

    if (!process_state_is_alive(stat.state)) {
        return -1;
    }

    process->starttime = stat.starttime;

    if (procfs_read_comm(pid, process->name, sizeof(process->name)) != 0) {
        return -1;
    }

    return process_is_alive(process) ? 0 : -1;
}

bool process_is_alive(const process_t *process) {
    if (process == NULL || process->pid <= 0) {
        return false;
    }

    procfs_stat_t stat;

    if (procfs_read_stat(process->pid, &stat) != 0) {
        return false;
    }

    return process_state_is_alive(stat.state) && stat.starttime == process->starttime;
}

static bool verify_named_process(pid_t pid, const char *target_name, uint64_t *starttime) {
    char name[256];
    procfs_stat_t before;
    procfs_stat_t after;

    if (procfs_read_stat(pid, &before) != 0 ||
        !process_state_is_alive(before.state) ||
        procfs_read_comm(pid, name, sizeof(name)) != 0 ||
        strcmp(name, target_name) != 0 ||
        procfs_read_stat(pid, &after) != 0 ||
        !process_state_is_alive(after.state) ||
        before.starttime != after.starttime) {
        return false;
    }

    *starttime = before.starttime;
    return true;
}

int process_discover(process_t *process) {
    if (process == NULL || !process->by_name) {
        return -1;
    }

    DIR *dir = opendir("/proc");

    if (dir == NULL) {
        return -1;
    }

    pid_t found_pid = 0;
    uint64_t found_starttime = 0;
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
            verify_named_process((pid_t)pid, process->name, &found_starttime)) {
            found_pid = (pid_t)pid;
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

    process->pid = found_pid;
    process->starttime = found_starttime;

    return 0;
}
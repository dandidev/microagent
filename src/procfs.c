#include "procfs.h"
#include "log.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

int procfs_parse_u64(const char *text, procfs_format_t format, uint64_t *value) {
    if (text == NULL || value == NULL) {
        return -1;
    }

    // Skip leading whitespace
    while (*text == ' ' || *text == '\t') {
        text++;
    }

    // Require at least one decimal digit
    if (*text < '0' || *text > '9') {
        return -1;
    }

    uint64_t number = 0;

    // Convert digits with overflow protection
    while (*text >= '0' && *text <= '9') {
        uint64_t digit = (uint64_t)(*text - '0');

        if (number > UINT64_MAX / 10 ||
            (number == UINT64_MAX / 10 && digit > UINT64_MAX % 10)) {
            return -1;
        }

        number = number * 10 + digit;
        text++;
    }

    // Validate the expected format
    switch (format) {
        case PROCFS_FORMAT_NUMBER:
            while (*text == ' ' || *text == '\t') {
                text++;
            }

            if (*text != '\n' || text[1] != '\0') {
                return -1;
            }

            break;

        case PROCFS_FORMAT_KB:
            if (*text != ' ' && *text != '\t') {
                return -1;
            }

            while (*text == ' ' || *text == '\t') {
                text++;
            }

            if (text[0] != 'k' || text[1] != 'B') {
                return -1;
            }

            text += 2;

            while (*text == ' ' || *text == '\t') {
                text++;
            }

            if (*text != '\n' || text[1] != '\0') {
                return -1;
            }

            break;

        case PROCFS_FORMAT_FIELD:
            if (*text != ' ') {
                return -1;
            }

            break;

        default:
            return -1;
    }

    // Store the validated value
    *value = number;

    return 0;
}

int procfs_read_comm(pid_t pid, char *buffer, size_t capacity) {
    char path[64];

    if (buffer == NULL || capacity < 2) {
        return -1;
    }

    snprintf(path, sizeof(path), "/proc/%d/comm", (int)pid);

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        int err = errno;
        log_warn("Cannot open %s: %s (errno=%d)", path, strerror(err), err);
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

int procfs_read_stat(pid_t pid, procfs_stat_t *stat) {
    if (pid <= 0 || stat == NULL) {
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
        int err = errno;
        log_warn("Cannot open %s: %s (errno=%d)", path, strerror(err), err);
        return -1;
    }

    size_t length = fread(buffer, 1, sizeof(buffer) - 1, fp);
    int read_error = ferror(fp);
    int read_errno = read_error ? errno : 0;
    int incomplete = !feof(fp);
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

    if (length == 0 || incomplete) {
        log_warn("Empty or incomplete content in %s", path);
        return -1;
    }

    buffer[length] = '\0';

    char *ptr = strrchr(buffer, ')');

    if (ptr == NULL || ptr[1] != ' ') {
        log_warn("Invalid process name field in %s", path);
        return -1;
    }

    ptr += 2;

    *stat = (procfs_stat_t){.state = *ptr};
#if WITH_STAT
    stat->metrics_valid = true;
#endif

    for (size_t position = 3; position < 22; position++) {
#if WITH_STAT
        uint64_t *value = NULL;

        switch (position) {
            case 10:
                value = &stat->minor_faults;
                break;
            case 12:
                value = &stat->major_faults;
                break;
            case 14:
                value = &stat->user_ticks;
                break;
            case 15:
                value = &stat->system_ticks;
                break;
        }

        if (value != NULL && procfs_parse_u64(ptr, PROCFS_FORMAT_FIELD, value) != 0) {
            log_warn("Invalid metric field %zu in %s", position, path);
            stat->metrics_valid = false;
        }
#endif
        while (*ptr != '\0' && *ptr != ' ') {
            ptr++;
        }

        while (*ptr == ' ') {
            ptr++;
        }

        if (*ptr == '\0') {
            log_warn("Missing stat fields in %s", path);
            return -1;
        }
    }

    if (procfs_parse_u64(ptr, PROCFS_FORMAT_FIELD, &stat->starttime) != 0) {
        log_warn("Invalid process start time in %s", path);
        return -1;
    }

    return 0;
}

#include "config.h"

#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

int config_init(config_t *config) {
    if (config == NULL) {
        return -1;
    }

    config->pid = getpid();
    config->process[0] = '\0';
    config->interval_ms = 1000;
    config->port = 8428;

    strcpy(config->host, "127.0.0.1");

    return 0;
}

int config_parse(config_t *config, int argc, char **argv) {
    bool pid_specified = false;
    bool process_specified = false;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--pid") == 0) {
            if (process_specified) {
                return -1;
            }

            pid_specified = true;

            if (i + 1 >= argc) {
                return -1;
            }

            char *end;
            errno = 0;

            long value = strtol(argv[++i], &end, 10);

            if (errno != 0 || *end != '\0' ||
                value <= 0 || value > INT_MAX) {
                return -1;
            }

            config->pid = (pid_t)value;

        } else if (strcmp(argv[i], "--interval") == 0) {
            if (i + 1 >= argc) {
                return -1;
            }

            char *end;
            errno = 0;

            long long value = strtoll(argv[++i], &end, 10); //ARM32

            if (errno != 0 || *end != '\0' ||
                value <= 0 || value > UINT32_MAX) {
                return -1;
            }

            config->interval_ms = (uint32_t)value;

        } else if (strcmp(argv[i], "--host") == 0) {
            if (i + 1 >= argc) {
                return -1;
            }

            const char *value = argv[++i];
            size_t length = strlen(value);

            if (length == 0 || length >= sizeof(config->host)) {
                return -1;
            }

            memcpy(config->host, value, length + 1);
        } else if (strcmp(argv[i], "--port") == 0) {
            if (i + 1 >= argc) {
                return -1;
            }

            char *end;
            errno = 0;

            long value = strtol(argv[++i], &end, 10);

            if (errno != 0 || *end != '\0' ||
                value <= 0 || value > UINT16_MAX) {
                return -1;
            }

            config->port = (uint16_t)value;

        } else if (strcmp(argv[i], "--process") == 0) {
            if (pid_specified) {
                return -1;
            }

            process_specified = true;
            
            if (i + 1 >= argc) {
                return -1;
            }

            i++;

            size_t length = strlen(argv[i]);

            if (length == 0 || length >= sizeof(config->process)) {
                return -1;
            }

            memcpy(config->process, argv[i], length + 1);
            config->pid = 0;
        } else {
            return -1;
        }
    }

    return 0;
}
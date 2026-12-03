#include "output_stdout.h"

#include <unistd.h>
#include <errno.h>

static int stdout_init(const config_t *config) {
    (void)config;

    return 0;
}

static int stdout_write(const char *data, size_t length) {
    if (data == NULL || length == 0) {
        return -1;
    }

    size_t used = 0;

    while (used < length) {
        ssize_t written = write(STDOUT_FILENO, data + used, length - used);

        if (written < 0 && errno == EINTR) {
            continue;
        }

        if (written <= 0) {
            return -1;
        }

        used += (size_t)written;
    }

    return 0;
}

static void stdout_close(void) {
}

const output_t output_stdout = {
    .name = "stdout",
    .init = stdout_init,
    .send = stdout_write,
    .cleanup = stdout_close
};
#include "output_stdout.h"
#include "signals.h"
#include "log.h"

#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>

#define STDOUT_POLL_TIMEOUT 100 // Poll timeout in milliseconds

static int original_flags = -1;

static int stdout_init(const config_t *config) {
    (void)config;

    // Get current file status flags
    original_flags = fcntl(STDOUT_FILENO, F_GETFL);

    if (original_flags < 0) {
        return -1;
    }

    // Enable non-blocking writes
    if (fcntl(STDOUT_FILENO, F_SETFL, original_flags | O_NONBLOCK) < 0) {
        original_flags = -1;
        return -1;
    }

    return 0;
}

static int stdout_wait(void) {
    struct pollfd fd = {
        .fd = STDOUT_FILENO,
        .events = POLLOUT // Wait until stdout is writable
    };

    while (signals_running()) {
        int result = poll(&fd, 1, STDOUT_POLL_TIMEOUT);

        if (result < 0) {
            // Interrupted by a signal
            if (errno == EINTR) {
                continue;
            }

            return -1;
        }

        // Timeout, check shutdown state again
        if (result == 0) {
            continue;
        }

        // POLLERR: I/O error
        // POLLHUP: Connection closed
        // POLLNVAL: Invalid file descriptor
        if (fd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
            return -1;
        }

        // Output is ready for writing
        if (fd.revents & POLLOUT) {
            return 0;
        }
    }

    return -1;
}

static int stdout_write(const char *data, size_t length) {
    if (data == NULL || length == 0) {
        return -1;
    }

    size_t used = 0;

    while (used < length && signals_running()) {
        ssize_t written = write(STDOUT_FILENO, data + used, length - used);

        if (written < 0) {
            // Interrupted by a signal
            if (errno == EINTR) {
                continue;
            }

            // Output is temporarily not writable
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                if (stdout_wait() != 0) {
                    return -1;
                }

                continue;
            }

            return -1;
        }

        if (written == 0) {
            return -1;
        }

        // Handle partial writes
        used += (size_t)written;
    }

    return used == length ? 0 : -1;
}

static void stdout_close(void) {
    // Restore original file status flags
    if (original_flags >= 0) {
        if (fcntl(STDOUT_FILENO, F_SETFL, original_flags) < 0) {
            log_warn("Failed to restore stdout flags");
        }

        original_flags = -1;
    }
}

const output_t output_stdout = {
    .name = "stdout",
    .trigger = OUTPUT_PERIODIC,
    .driver.periodic = {
        .init = stdout_init,
        .send = stdout_write,
        .cleanup = stdout_close
    }
};

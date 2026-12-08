#include "signals.h"

#include <signal.h>
#include <stddef.h>
#include <errno.h>
#include <sys/select.h>

// Signal-safe shutdown flag
static volatile sig_atomic_t running = 1;

static void handle_signal(int sig) {
    (void)sig;

    // Request a graceful shutdown
    running = 0;
}

int signals_init(void) {
    struct sigaction sa = {0};

    // Set custom signal handler
    sa.sa_handler = handle_signal;

    // Do not block additional signals during handler execution
    sigemptyset(&sa.sa_mask);

    // Do not automatically restart interrupted system calls
    sa.sa_flags = 0;

    // Handle shutdown signals
    if (sigaction(SIGINT, &sa, NULL) != 0 || sigaction(SIGTERM, &sa, NULL) != 0) {
        return -1;
    }

    // Ignore broken pipe signals
    sa.sa_handler = SIG_IGN;

    if (sigaction(SIGPIPE, &sa, NULL) != 0) {
        return -1;
    }

    return 0;
}

bool signals_running(void) {
    return running != 0;
}

int signals_wait_until(const struct timespec *deadline) {
    if (deadline == NULL) {
        return EINVAL;
    }

    sigset_t mask;
    sigset_t previous_mask;

    // Block shutdown signals before checking the running state
    sigemptyset(&mask);
    sigaddset(&mask, SIGINT);
    sigaddset(&mask, SIGTERM);

    if (sigprocmask(SIG_BLOCK, &mask, &previous_mask) != 0) {
        return errno;
    }

    int result = 0;

    if (!signals_running()) {
        result = EINTR;
    } else {
        struct timespec now;

        if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
            result = errno;
        } else {
            // Calculate the remaining time until the deadline
            struct timespec timeout;

            timeout.tv_sec = deadline->tv_sec - now.tv_sec;
            timeout.tv_nsec = deadline->tv_nsec - now.tv_nsec;

            if (timeout.tv_nsec < 0) {
                timeout.tv_sec--;
                timeout.tv_nsec += 1000000000L;
            }

            // Wait only if the deadline has not passed
            if (timeout.tv_sec > 0 || (timeout.tv_sec == 0 && timeout.tv_nsec > 0)) {
                // Atomically restore the previous signal mask and wait
                if (pselect(0, NULL, NULL, NULL, &timeout, &previous_mask) < 0) {
                    result = errno;
                }
            }
        }
    }

    // Restore the original signal mask
    if (sigprocmask(SIG_SETMASK, &previous_mask, NULL) != 0) {
        return errno;
    }

    if (!signals_running()) {
        return EINTR;
    }

    return result;
}
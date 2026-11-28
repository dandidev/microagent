#include <errno.h>

#include "scheduler.h"

int scheduler_init(scheduler_t *scheduler, uint32_t interval_ms) {
    if (scheduler == NULL || interval_ms == 0) {
        return -1;
    }

    scheduler->interval_ms = interval_ms;
    scheduler->overruns = 0;
    scheduler->missed_cycles = 0;

    if (clock_gettime(CLOCK_MONOTONIC, &scheduler->next) != 0) {
        return -1;
    }

    scheduler->next.tv_sec += interval_ms / 1000;
    scheduler->next.tv_nsec += (interval_ms % 1000) * 1000000L;

    if (scheduler->next.tv_nsec >= 1000000000L) {
        scheduler->next.tv_sec++;
        scheduler->next.tv_nsec -= 1000000000L;
    }

    return 0;
}

int scheduler_wait_next(scheduler_t *scheduler) {
    struct timespec now;

    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
        return -1;
    }

    if (now.tv_sec > scheduler->next.tv_sec ||
        (now.tv_sec == scheduler->next.tv_sec &&
         now.tv_nsec > scheduler->next.tv_nsec)) {

        scheduler->overruns++;

        // Handle missed cycles

        int64_t elapsed_ns = (int64_t)(now.tv_sec - scheduler->next.tv_sec) * 1000000000LL + (now.tv_nsec - scheduler->next.tv_nsec);
        uint64_t interval_ns = (uint64_t)scheduler->interval_ms * 1000000ULL;

        scheduler->missed_cycles += (uint64_t)elapsed_ns / interval_ns + 1;
        scheduler->next = now;

    } else {

        // Wait until next

        int result = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &scheduler->next, NULL);

        if (result == EINTR) {
            return 0;
        }

        if (result != 0) {
            return -1;
        }

    }

    scheduler->next.tv_sec += scheduler->interval_ms / 1000;
    scheduler->next.tv_nsec += (scheduler->interval_ms % 1000) * 1000000L;

    if (scheduler->next.tv_nsec >= 1000000000L) {
        scheduler->next.tv_sec++;
        scheduler->next.tv_nsec -= 1000000000L;
    }

    return 0;
}
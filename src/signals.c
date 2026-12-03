#include "signals.h"

#include <signal.h>
#include <stddef.h>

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
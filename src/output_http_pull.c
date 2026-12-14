#include "output_http_pull.h"
#include "log.h"
#include "signals.h"

#include <arpa/inet.h>
#include <errno.h>
#include <microhttpd.h>
#include <signal.h>
#include <string.h>
#include <strings.h>
#include <sys/select.h>

#define PULL_CONNECTION_LIMIT 8U
#define PULL_CONNECTION_MEMORY (32U * 1024U)
#define PULL_INACTIVITY_SECONDS 5U

typedef struct {
    char *buffer;
    size_t capacity;
    output_collect_fn collect;
    void *context;
    int collection_result;
    bool finished;
} pull_state_t;

static char request_ready;
static char terminal_request;

static enum MHD_Result queue_response(struct MHD_Connection *connection, unsigned int status,
                                      struct MHD_Response *response, bool close_connection) {
    if (response == NULL) {
        return MHD_NO;
    }

    const char *content_type = status == MHD_HTTP_OK ? "text/plain; version=0.0.4; charset=utf-8" : "text/plain; charset=utf-8";
    enum MHD_Result result = MHD_NO;
    if (MHD_add_response_header(response, MHD_HTTP_HEADER_CONTENT_TYPE, content_type) == MHD_YES &&
        (status != MHD_HTTP_METHOD_NOT_ALLOWED || MHD_add_response_header(response, MHD_HTTP_HEADER_ALLOW, "GET") == MHD_YES) &&
        (!close_connection || MHD_add_response_header(response, MHD_HTTP_HEADER_CONNECTION, "close") == MHD_YES)) {
        result = MHD_queue_response(connection, status, response);
    }

    MHD_destroy_response(response);
    return result;
}

static enum MHD_Result queue_error(struct MHD_Connection *connection, unsigned int status, const char *message, bool close_connection) {
    return queue_response(connection, status, MHD_create_response_from_buffer_static(strlen(message), message), close_connection);
}

typedef struct {
    bool content_length_seen;
    bool invalid_body;
} request_framing_t;

static enum MHD_Result check_framing(void *context, enum MHD_ValueKind kind, const char *key, const char *value) {
    request_framing_t *framing = context;
    (void)kind;

    if (strcasecmp(key, MHD_HTTP_HEADER_TRANSFER_ENCODING) == 0) {
        framing->invalid_body = true;
    } else if (strcasecmp(key, MHD_HTTP_HEADER_CONTENT_LENGTH) == 0) {
        framing->invalid_body = framing->content_length_seen || value == NULL ||
                                *value == '\0' || value[strspn(value, "0")] != '\0';
        framing->content_length_seen = true;
    }

    return framing->invalid_body ? MHD_NO : MHD_YES;
}

static enum MHD_Result handle_request(void *context, struct MHD_Connection *connection, const char *path, const char *method,
                                      const char *version, const char *upload_data, size_t *upload_size, void **request) {
    pull_state_t *state = context;
    (void)version;
    (void)upload_data;

    if (!signals_running() || *upload_size != 0) {
        return MHD_NO;
    }

    if (*request == NULL) {
        if (path == NULL || strcmp(path, "/metrics") != 0) {
            return queue_error(connection, MHD_HTTP_NOT_FOUND, "Not found\n", true);
        }
        if (strcmp(method, MHD_HTTP_METHOD_GET) != 0) {
            return queue_error(connection, MHD_HTTP_METHOD_NOT_ALLOWED, "Method not allowed\n", true);
        }

        request_framing_t framing = {0};
        MHD_get_connection_values(connection, MHD_HEADER_KIND, check_framing, &framing);
        if (framing.invalid_body) {
            return queue_error(connection, MHD_HTTP_BAD_REQUEST, "Request bodies are not supported\n", true);
        }

        // Wait for libmicrohttpd to report the complete request before collecting.
        *request = &request_ready;
        return MHD_YES;
    }

    if (state->collection_result == COLLECTION_PROCESS_TERMINATED) {
        return queue_error(connection, MHD_HTTP_SERVICE_UNAVAILABLE, "Metrics unavailable\n", true);
    }

    int length = state->collect(state->context, state->buffer, state->capacity);
    state->collection_result = length;
    if (state->collection_result == COLLECTION_PROCESS_TERMINATED) {
        *request = &terminal_request;
        enum MHD_Result result = queue_error(connection, MHD_HTTP_SERVICE_UNAVAILABLE, "Metrics unavailable\n", true);
        if (result != MHD_YES) {
            state->finished = true;
        }
        return result;
    }
    if (length == COLLECTION_ENCODING_FAILED || (length > 0 && (size_t)length > state->capacity)) {
        return queue_error(connection, MHD_HTTP_INTERNAL_SERVER_ERROR, "Encoding failed\n", false);
    }
    if (length <= 0) {
        return queue_error(connection, MHD_HTTP_SERVICE_UNAVAILABLE, "Metrics unavailable\n", false);
    }

    struct MHD_Response *response = MHD_create_response_from_buffer((size_t)length, state->buffer, MHD_RESPMEM_MUST_COPY);
    if (response == NULL) {
        return queue_error(connection, MHD_HTTP_INTERNAL_SERVER_ERROR, "Response allocation failed\n", true);
    }
    return queue_response(connection, MHD_HTTP_OK, response, false);
}

static void request_completed(void *context, struct MHD_Connection *connection, void **request,
                              enum MHD_RequestTerminationCode reason) {
    pull_state_t *state = context;
    (void)connection;
    (void)reason;

    if (*request == &terminal_request) {
        state->finished = true;
    }
}

static int wait_for_connections(struct MHD_Daemon *daemon, pull_state_t *state) {
    sigset_t shutdown_signals;
    sigemptyset(&shutdown_signals);
    sigaddset(&shutdown_signals, SIGINT);
    sigaddset(&shutdown_signals, SIGTERM);

    while (signals_running() && !state->finished) {
        fd_set read_fds, write_fds, except_fds;
        FD_ZERO(&read_fds);
        FD_ZERO(&write_fds);
        FD_ZERO(&except_fds);
        MHD_socket max_fd = MHD_INVALID_SOCKET;
        if (MHD_get_fdset(daemon, &read_fds, &write_fds, &except_fds, &max_fd) != MHD_YES) {
            return -1;
        }

        uint64_t timeout_ms;
        struct timespec timeout;
        const struct timespec *wait = NULL;
        if (MHD_get_timeout64(daemon, &timeout_ms) == MHD_YES) {
            timeout.tv_sec = (time_t)(timeout_ms / 1000);
            timeout.tv_nsec = (long)(timeout_ms % 1000) * 1000000L;
            wait = &timeout;
        }

        sigset_t previous_mask;
        if (sigprocmask(SIG_BLOCK, &shutdown_signals, &previous_mask) != 0) {
            return -1;
        }

        int ready = -1;
        int wait_error = EINTR;
        if (signals_running()) {
            // Atomically restore the signal mask when entering the wait.
            ready = pselect(max_fd + 1, &read_fds, &write_fds, &except_fds, wait, &previous_mask);
            wait_error = errno;
        }
        if (sigprocmask(SIG_SETMASK, &previous_mask, NULL) != 0) {
            return -1;
        }
        if (!signals_running()) {
            break;
        }
        if (ready < 0) {
            if (wait_error == EINTR) {
                continue;
            }
            return -1;
        }
        if (MHD_run_from_select(daemon, &read_fds, &write_fds, &except_fds) != MHD_YES) {
            return -1;
        }
    }

    return 0;
}

static int http_pull_run(const config_t *config, char *buffer, size_t capacity,
                         output_collect_fn collect, void *context) {
    pull_state_t state = {.buffer = buffer, .capacity = capacity, .collect = collect, .context = context};
    http_pull_address_t address = config->pull.address;
    const struct sockaddr *bind_address = NULL;
    const void *numeric_address = NULL;
    int family = AF_UNSPEC;
    unsigned int flags = MHD_USE_DUAL_STACK;

    if (config->pull.address_length == sizeof(address.ipv6)) {
        address.ipv6.sin6_port = htons(config->pull.port);
        bind_address = (const struct sockaddr *)&address.ipv6;
        numeric_address = &address.ipv6.sin6_addr;
        family = AF_INET6;
        flags = MHD_USE_IPv6;
    } else if (config->pull.address_length == sizeof(address.ipv4)) {
        address.ipv4.sin_port = htons(config->pull.port);
        bind_address = (const struct sockaddr *)&address.ipv4;
        numeric_address = &address.ipv4.sin_addr;
        family = AF_INET;
        flags = 0;
    }

    char host[INET6_ADDRSTRLEN] = "dual";
    if (numeric_address != NULL && inet_ntop(family, numeric_address, host, sizeof(host)) == NULL) {
        return -1;
    }

    struct MHD_Daemon *daemon = MHD_start_daemon(flags, config->pull.port, NULL, NULL, handle_request, &state,
                                                MHD_OPTION_SOCK_ADDR_LEN, config->pull.address_length, bind_address,
                                                MHD_OPTION_APP_FD_SETSIZE, FD_SETSIZE,
                                                MHD_OPTION_CLIENT_DISCIPLINE_LVL, 1,
                                                MHD_OPTION_CONNECTION_LIMIT, PULL_CONNECTION_LIMIT,
                                                MHD_OPTION_CONNECTION_MEMORY_LIMIT, (size_t)PULL_CONNECTION_MEMORY,
                                                MHD_OPTION_CONNECTION_TIMEOUT, PULL_INACTIVITY_SECONDS,
                                                MHD_OPTION_NOTIFY_COMPLETED, request_completed, (void *)&state,
                                                MHD_OPTION_END);
    if (daemon == NULL) {
        log_error("Failed to start HTTP Pull on %s port %u", host, (unsigned int)config->pull.port);
        return -1;
    }

    log_info("HTTP Pull listening on %s port %u (/metrics)", host, (unsigned int)config->pull.port);
    int status = wait_for_connections(daemon, &state);
    MHD_stop_daemon(daemon);
    if (status != 0) {
        log_error("HTTP Pull event loop failed");
    }
    return status;
}

static int config_set_listen_address(config_t *config, const char *value) {
    http_pull_address_t address = {0};
    socklen_t length = 0;

    if (inet_pton(AF_INET, value, &address.ipv4.sin_addr) == 1) {
        address.ipv4.sin_family = AF_INET;
        length = sizeof(address.ipv4);
    } else if (inet_pton(AF_INET6, value, &address.ipv6.sin6_addr) == 1) {
        address.ipv6.sin6_family = AF_INET6;
        length = sizeof(address.ipv6);
    } else if (strcmp(value, "dual") != 0) {
        return -1;
    }

    config->pull.address = address;
    config->pull.address_length = length;
    return 0;
}

static int config_set_listen_port(config_t *config, const char *value) {
    uint64_t number;
    if (config_parse_number(value, UINT16_MAX, &number) != 0) {
        return -1;
    }

    config->pull.port = (uint16_t)number;
    return 0;
}

static const config_option_t pull_options[] = {
    {"--listen-address", "MICROAGENT_LISTEN_ADDRESS", "addr", "Numeric bind address or dual",
     "127.0.0.1", config_set_listen_address},
    {"--listen-port", "MICROAGENT_LISTEN_PORT", "port", "HTTP Pull port", "9469", config_set_listen_port},
    {0}
};

const output_t output_http_pull = {
    .name = "http-pull",
    .options = pull_options,
    .trigger = OUTPUT_REQUEST_DRIVEN,
    .driver.serve = http_pull_run
};

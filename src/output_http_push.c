#define _GNU_SOURCE

#include "output_http_push.h"
#include "log.h"
#include "signals.h"

#include <sys/socket.h>
#include <sys/uio.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <sys/time.h>
#include <time.h>

#if WITH_DNS
#include <netdb.h>
#endif

#define NS_PER_SECOND INT64_C(1000000000)
#define TCP_BUDGET_NS (3 * NS_PER_SECOND)

static const struct timeval timeout = {
    .tv_sec = 3,
    .tv_usec = 0
};

static http_push_address_t addr;
static socklen_t addr_length;
static char request_header[640];
static int sockfd = -1;

#if WITH_DNS
static char target_host[256];
static char target_service[6];
#endif

static void http_push_disconnect(void) {
    if (sockfd >= 0) {
        close(sockfd);
        sockfd = -1;
    }
}

static int64_t monotonic_ns(void) {
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
        return -1;
    }

    return (int64_t)now.tv_sec * NS_PER_SECOND + now.tv_nsec;
}

static int http_push_wait_connected(int fd, int64_t deadline) {
    sigset_t mask;
    sigset_t previous_mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGINT);
    sigaddset(&mask, SIGTERM);

    // Atomically unblock shutdown signals when entering ppoll.
    if (sigprocmask(SIG_BLOCK, &mask, &previous_mask) != 0) {
        return -1;
    }

    int status = -1;
    struct pollfd candidate = {.fd = fd, .events = POLLOUT};
    while (signals_running()) {
        int64_t now = monotonic_ns();
        if (now < 0 || now >= deadline) {
            break;
        }

        int64_t remaining = deadline - now;
        struct timespec wait = {
            .tv_sec = remaining / NS_PER_SECOND,
            .tv_nsec = remaining % NS_PER_SECOND
        };
        int ready = ppoll(&candidate, 1, &wait, &previous_mask);
        if (ready < 0 && errno == EINTR) {
            continue;
        }
        if (ready > 0) {
            int error;
            socklen_t length = sizeof(error);
            if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &error, &length) == 0 &&
                error == 0 && (candidate.revents & POLLOUT) != 0) {
                status = 0;
            }
        }
        break;
    }

    if (sigprocmask(SIG_SETMASK, &previous_mask, NULL) != 0 || !signals_running()) {
        return -1;
    }

    return status;
}

static int http_push_connect_address(int family, int type, int protocol, const struct sockaddr *address,
                                socklen_t length, int64_t deadline) {
    int fd = socket(family, type | SOCK_NONBLOCK, protocol);

    if (fd < 0) {
        return -1;
    }

    int status = -1;
    if (signals_running()) {
        status = connect(fd, address, length);
        if (status != 0 && errno == EINPROGRESS) {
            status = http_push_wait_connected(fd, deadline);
        }
    }

    int64_t now = monotonic_ns();
    if (status != 0 || !signals_running() || now < 0 || now >= deadline ||
        fcntl(fd, F_SETFL, 0) != 0 ||
        setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) != 0 ||
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout)) != 0) {
        close(fd);
        return -1;
    }

    sockfd = fd;
    log_info("HTTP connected");
    return 0;
}

static int http_push_connect(void) {
    if (!signals_running()) {
        return -1;
    }

    if (sockfd >= 0) {
        return 0;
    }

#if WITH_DNS
    if (addr_length == 0) {
        struct addrinfo hints = {
            .ai_family = AF_UNSPEC,
            .ai_socktype = SOCK_STREAM,
            .ai_protocol = IPPROTO_TCP,
            .ai_flags = AI_NUMERICSERV
        };
        struct addrinfo *result = NULL;
        int rc = getaddrinfo(target_host, target_service, &hints, &result);

        if (rc != 0) {
            log_debug("Host resolution failed for %s: %s", target_host, gai_strerror(rc));
            return -1;
        }

        int64_t start = monotonic_ns();
        int status = -1;
        if (start >= 0) {
            int64_t deadline = start + TCP_BUDGET_NS;
            int64_t candidates_left = 0;
            for (const struct addrinfo *candidate = result; candidate != NULL; candidate = candidate->ai_next) {
                candidates_left++;
            }

            for (const struct addrinfo *candidate = result; candidate != NULL && signals_running(); candidate = candidate->ai_next) {
                int64_t now = monotonic_ns();
                if (now < 0 || now >= deadline) {
                    break;
                }

                // Divide the remaining time evenly and pass unused time to later addresses.
                int64_t candidate_deadline = now + (deadline - now) / candidates_left;
                status = http_push_connect_address(candidate->ai_family, candidate->ai_socktype, candidate->ai_protocol,
                                              candidate->ai_addr, candidate->ai_addrlen, candidate_deadline);
                if (status == 0) {
                    break;
                }
                candidates_left--;
            }
        }

        freeaddrinfo(result);
        return status;
    }
#endif

    int64_t start = monotonic_ns();
    if (start < 0) {
        return -1;
    }

    int family = addr_length == sizeof(addr.ipv6) ? AF_INET6 : AF_INET;
    return http_push_connect_address(family, SOCK_STREAM, 0, (const struct sockaddr *)&addr, addr_length, start + TCP_BUDGET_NS);
}

static int http_push_init(const config_t *config) {
    if (config == NULL) {
        return -1;
    }

    http_push_disconnect();

    addr = config->target_address;
    addr_length = config->target_address_length;
    bool ipv6 = addr_length == sizeof(addr.ipv6);
    if (ipv6) {
        addr.ipv6.sin6_port = htons(config->target_port);
    } else if (addr_length != 0) {
        addr.ipv4.sin_port = htons(config->target_port);
    }

    #if WITH_DNS
        if (addr_length == 0) {
            strcpy(target_host, config->target_host);
            snprintf(target_service, sizeof(target_service), "%u", (unsigned int)config->target_port);
        }
    #endif

    const char *left_bracket = ipv6 ? "[" : "";
    const char *right_bracket = ipv6 ? "]" : "";
    int length = snprintf(request_header, sizeof(request_header),
        "POST %s HTTP/1.1\r\n"
        "Host: %s%s%s:%u\r\n"
        "Content-Type: text/plain\r\n",
        config->target_path, left_bracket, config->target_host, right_bracket, (unsigned int)config->target_port);

    if (length < 0 || (size_t)length >= sizeof(request_header)) {
        return -1;
    }

    log_info("HTTP endpoint: http://%s%s%s:%u%s", left_bracket, config->target_host, right_bracket, (unsigned int)config->target_port, config->target_path);

    return 0;
}

static int send_request(int fd, const char *header, size_t header_length, const char *data, size_t length) {
    struct iovec buffers[] = {
        {(void *)header, header_length},
        {(void *)data, length}
    };
    struct msghdr message = {.msg_iov = buffers, .msg_iovlen = 2};

    while (message.msg_iovlen > 0 && signals_running()) {
        ssize_t sent = sendmsg(fd, &message, MSG_NOSIGNAL);

        if (sent < 0 && errno == EINTR) {
            continue;
        }

        if (sent <= 0) {
            return -1;
        }

        size_t used = (size_t)sent;

        while (message.msg_iovlen > 0 && used >= message.msg_iov->iov_len) {
            used -= message.msg_iov->iov_len;
            message.msg_iov++;
            message.msg_iovlen--;
        }

        if (used > 0) {
            message.msg_iov->iov_base = (char *)message.msg_iov->iov_base + used;
            message.msg_iov->iov_len -= used;
        }
    }

    // Fail if shutdown interrupted the request
    return message.msg_iovlen == 0 ? 0 : -1;
}

static int parse_status_line(const char *response, int *major, int *minor, int *status_code) {
    const char *end = strstr(response, "\r\n");

    if (end == NULL || end - response < 13) {
        return -1;
    }

    // Validate HTTP version format
    if (memcmp(response, "HTTP/", 5) != 0 ||
        response[5] < '0' || response[5] > '9' ||
        response[6] != '.' ||
        response[7] < '0' || response[7] > '9' ||
        response[8] != ' ') {
        return -1;
    }

    // Validate status code format and range
    if (response[9] < '1' || response[9] > '5' ||
        response[10] < '0' || response[10] > '9' ||
        response[11] < '0' || response[11] > '9' ||
        response[12] != ' ') {
        return -1;
    }

    // Convert validated digits
    *major = response[5] - '0';
    *minor = response[7] - '0';

    *status_code = (response[9] - '0') * 100 + (response[10] - '0') * 10 + (response[11] - '0');

    return 0;
}

static int receive_response(void) {
    char response[2048];
    size_t used = 0;
    char *header_end = NULL;

    response[0] = '\0';

    /* Read the complete HTTP response header */
    while (used < sizeof(response) - 1 && signals_running()) {
        ssize_t received = recv(sockfd, response + used, sizeof(response) - used - 1, 0);

        if (received < 0 && errno == EINTR) {
            continue;
        }

        if (received <= 0) {
            http_push_disconnect();
            return -1;
        }

        used += (size_t)received;
        response[used] = '\0';

        header_end = strstr(response, "\r\n\r\n");

        if (header_end != NULL) {
            break;
        }
    }

    if (header_end == NULL) {
        http_push_disconnect();
        return -1;
    }

    log_debug("HTTP response:\n%.*s", (int)(header_end + 4 - response), response);

    int status_code = 0;
    int major = 0;
    int minor = 0;

    if (parse_status_line(response, &major, &minor, &status_code) != 0) {
        http_push_disconnect();
        return -1;
    }

    log_debug("HTTP status code: %d", status_code);

    /* Reuse only bodyless HTTP/1.1 204 responses */
    if (major != 1 || minor != 1 || status_code != 204 || header_end + 4 != response + used) {
        http_push_disconnect();

        return (status_code >= 200 && status_code < 300) ? 0 : -1;
    }

    /* Inspect response headers */
    char *line = strstr(response, "\r\n") + 2;

    while (line < header_end) {
        char *end = strstr(line, "\r\n");

        if (end == NULL) {
            http_push_disconnect();
            return -1;
        }

        *end = '\0';

        char *colon = strchr(line, ':');

        if (colon == NULL) {
            http_push_disconnect();
            return -1;
        }

        *colon = '\0';

        if (strcasecmp(line, "Connection") == 0) {
            char *value = colon + 1;

            while (*value != '\0') {
                while (*value == ' ' || *value == '\t' || *value == ',') {
                    value++;
                }

                char *token = value;

                while (*value != '\0' && *value != ',' && *value != ' ' && *value != '\t') {
                    value++;
                }

                if (value - token == 5 && strncasecmp(token, "close", 5) == 0) {
                    http_push_disconnect();
                    return 0;
                }
            }
        }

        if (strcasecmp(line, "Transfer-Encoding") == 0 || strcasecmp(line, "Content-Length") == 0) {
            http_push_disconnect();
            return 0;
        }

        line = end + 2;
    }

    return 0;
}

static int http_push_send(const char *data, size_t length) {
    if (data == NULL || length == 0 || !signals_running()) {
        return -1;
    }

    char header[768];

    /* Build HTTP request header */
    int header_length = snprintf(header, sizeof(header),
        "%s"
        "Content-Length: %zu\r\n"
        "Connection: keep-alive\r\n"
        "\r\n", request_header, length);

    if (header_length < 0 || (size_t)header_length >= sizeof(header)) {
        return -1;
    }

    /* Establish connection if needed */
    if (sockfd == -1) {
        if (http_push_connect() != 0) {
            return -1;
        }
    }

    log_debug("HTTP request:\n%s%.*s", header, (int)length, data);

    /* Send header and payload */
    if (send_request(sockfd, header, (size_t)header_length, data, length) != 0) {
        http_push_disconnect();
        return -1;
    }

    return receive_response();
}

const output_t output_http_push = {
    .name = "http-push",
    .trigger = OUTPUT_PERIODIC,
    .driver.periodic = {
        .init = http_push_init,
        .send = http_push_send,
        .cleanup = http_push_disconnect
    }
};

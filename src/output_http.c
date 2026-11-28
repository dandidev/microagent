#include "output_http.h"

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <sys/time.h>

struct timeval timeout = {
    .tv_sec = 3,
    .tv_usec = 0
};

static struct sockaddr_in addr;
static char host_header[64];

static int http_init(const char *host, uint16_t port) {
    
    addr = (struct sockaddr_in){0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (inet_pton(AF_INET, host, &addr.sin_addr) != 1) {
        return -1;
    }

    int length = snprintf(host_header, sizeof(host_header), "Host: %s:%u\r\n", host, (unsigned int)port);

    if (length < 0 || (size_t)length >= sizeof(host_header)) {
        return -1;
    }

    return 0;
}

static int send_bytes(int fd, const char *data, size_t length) {

    size_t sent = 0;

    while (sent < length) {
        ssize_t n = send(fd, data + sent, length - sent, MSG_NOSIGNAL);

        if (n < 0 && errno == EINTR) {
            continue;
        }
            
        if (n <= 0) {
            return -1;
        }

        sent += (size_t)n;
    }

    return 0;
}

static int http_send(const char *data, size_t length) {

    char header[256];
    char response[256];

    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd < 0) {
        return -1;
    }

    if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) != 0 || setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout)) != 0) {
        close(fd);
        return -1;
    }

    int result = connect(fd, (struct sockaddr *)&addr, sizeof(addr));

    if (result != 0) {
        close(fd);
        return -1;
    }

    /* build header */
    int header_length = snprintf(header, sizeof(header),
        "POST /api/v1/import/prometheus HTTP/1.1\r\n" 
        "%s"
        "Content-Type: text/plain\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n", host_header, length);

    if (header_length < 0 || (size_t)header_length >= sizeof(header)) {
        close(fd);
        return -1;
    }

    /* send header and body data */
    if (send_bytes(fd, header, (size_t)header_length) != 0 || send_bytes(fd, data, length) != 0) {

        close(fd);
        return -1;
    }

    /* response */
    size_t used = 0;
    response[0] = '\0';

    while (used < sizeof(response) - 1 &&
        strstr(response, "\r\n") == NULL) {

        ssize_t received = recv(fd, response + used,
                                sizeof(response) - used - 1, 0);

        if (received < 0 && errno == EINTR)
            continue;

        if (received <= 0) {
            close(fd);
            return -1;
        }

        used += (size_t)received;
        response[used] = '\0';
    }

    int status_code = 0;

    if (strstr(response, "\r\n") != NULL) {
        sscanf(response, "HTTP/%*s %d", &status_code);
    }

    close(fd);

    printf("HTTP Status code: %d\n", status_code);

    return (status_code >= 200 && status_code < 300) ? 0 : -1;
}

const output_t output_http = {
    .name = "http",
    .init = http_init,
    .send = http_send
};



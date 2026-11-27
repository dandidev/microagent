#include "output_http.h"

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>

static int http_send(const char *data, size_t length) {
    (void)data;
    (void)length;

    char header[256];
    char response[256];

    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd < 0)
        return -1;

    struct sockaddr_in addr = {0};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8428);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int result = connect(fd, (struct sockaddr *)&addr, sizeof(addr));

    /* build header */
    int n = snprintf(header, sizeof(header),
        "POST /api/v1/import/prometheus HTTP/1.1\r\n"
        "Host: 127.0.0.1:8428\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n", length);

    if (n < 0 || (size_t)n >= sizeof(header)) {
        close(fd);
        return -1;
    }

    /* send data */
    if (send(fd, header, (size_t)n, MSG_NOSIGNAL) != n || send(fd, data, length, MSG_NOSIGNAL) != (ssize_t)length) {
        close(fd);

        return -1;
    }

    /* response */
    ssize_t received = recv(fd, response, sizeof(response) - 1, 0);

    if (received > 0) {
        response[received] = '\0';
        printf("%s\n", response);
    }

    close(fd);

    return received > 0 ? 0 : -1;
}

const output_t output_http = {
    .name = "http",
    .send = http_send
};



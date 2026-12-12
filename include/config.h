#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <sys/types.h>
#if WITH_OUTPUT_HTTP_PUSH
#include <netinet/in.h>

typedef union {
    struct sockaddr_in ipv4;
    struct sockaddr_in6 ipv6;
} http_push_address_t;
#endif

typedef struct {
    // Process selection
    pid_t pid;
    char process[256];

    // Metric identity
    char service[256];
    char instance[256];
    char hostname[256];

    // Collection
    uint32_t interval_ms;

    // Destination
    char target_host[256];
    uint16_t target_port;
    char target_path[256];
#if WITH_OUTPUT_HTTP_PUSH
    http_push_address_t target_address;
    socklen_t target_address_length;
#endif

    // Output
    char output[10];
} config_t;

int config_init(config_t *config);
int config_load_env(config_t *config);
int config_parse(config_t *config, int argc, char **argv);
void config_print_help(void);
void config_print_version(void);


#endif
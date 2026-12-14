#ifndef CONFIG_H
#define CONFIG_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <netinet/in.h>

#if WITH_OUTPUT_HTTP_PUSH
typedef union {
    struct sockaddr_in ipv4;
    struct sockaddr_in6 ipv6;
} http_push_address_t;

typedef struct {
    char host[256];
    char path[256];
    http_push_address_t address;
    socklen_t address_length;
    uint16_t port;
} http_push_config_t;
#endif

#if WITH_OUTPUT_HTTP_PULL
typedef union {
    struct sockaddr_in ipv4;
    struct sockaddr_in6 ipv6;
} http_pull_address_t;

typedef struct {
    http_pull_address_t address;
    socklen_t address_length;
    uint16_t port;
} http_pull_config_t;
#endif

struct output;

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

    const struct output *output;
#if WITH_OUTPUT_HTTP_PUSH
    http_push_config_t push;
#endif
#if WITH_OUTPUT_HTTP_PULL
    http_pull_config_t pull;
#endif
} config_t;

typedef struct {
    const char *cli;
    const char *environment;
    const char *argument;
    const char *description;
    const char *default_value;
    int (*set)(config_t *config, const char *value);
} config_option_t;

int config_parse_number(const char *value, uint64_t max, uint64_t *result);
int config_parse_string(const char *value, char *buffer, size_t capacity);
int config_init(config_t *config);
int config_load_env(config_t *config);
int config_parse(config_t *config, int argc, char **argv);
void config_print_help(void);
void config_print_version(void);


#endif

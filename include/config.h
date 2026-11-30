#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <sys/types.h>
#include <stdbool.h>

typedef struct {
    pid_t pid;
    char process[256];
    uint32_t interval_ms;
    char host[256];
    uint16_t port;
} config_t;

int config_init(config_t *config);
int config_parse(config_t *config, int argc, char **argv);

#endif
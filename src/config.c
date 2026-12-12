#include "config.h"
#include "output.h"

#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <arpa/inet.h>
#if WITH_OUTPUT_HTTP_PUSH
#include <net/if.h>
#endif

void config_print_version(void) {
    printf("MicroAgent %s\n", MICROAGENT_VERSION);
}

void config_print_help(void) {
    printf(
        "Usage: microagent [OPTIONS]\n"
        "\n"
        "Process selection:\n"
        "  --pid <pid>              Monitor a process by PID\n"
        "  --process <name>         Monitor a process by name\n"
        "\n"
        "Metric labels:\n"
        "  --hostname <name>        Override the hostname\n"
        "  --service <name>         Set the service name\n"
        "  --instance <name>        Set the instance name\n"
        "\n"
        "Collection:\n"
        "  --interval <ms>          Collection interval (default: 1000)\n"
        "\n"
        "Output:\n"
    );

    const output_t *default_output = output_default();
    if (default_output == NULL) {
        puts("  No outputs enabled");
    } else {
        const output_t *const *enabled = output_enabled();
        printf("  --output <name>          Output: %s", default_output->name);
        for (size_t i = 1; enabled[i] != NULL; i++) {
            printf(", %s", enabled[i]->name);
        }
        printf(" (default: %s)\n", default_output->name);
    }

    printf(
        #if WITH_OUTPUT_HTTP_PUSH
        "  --target-host <host>     Target host (default: 127.0.0.1)\n"
        "                           IPv6: ::1 or [::1]; link-local: fe80::1%%eth0\n"
        "  --target-port <port>     Target port (default: 8428)\n"
        "  --target-path <path>     Target path (default: /api/v1/import/prometheus)\n"
        #endif
        #if WITH_OUTPUT_HTTP_PULL
        "  --listen-address <addr>  Numeric bind address or dual (default: 127.0.0.1)\n"
        "  --listen-port <port>     HTTP Pull port (default: 9469)\n"
        #endif
        "\n"
        "General:\n"
        "  --help                   Show this help and exit\n"
        "  --version                Show version and exit\n"
        "\n"
        "Environment variables:\n"
        "  MICROAGENT_PID           --pid\n"
        "  MICROAGENT_PROCESS       --process\n"
        "  MICROAGENT_HOSTNAME      --hostname\n"
        "  MICROAGENT_SERVICE       --service\n"
        "  MICROAGENT_INSTANCE      --instance\n"
        "  MICROAGENT_INTERVAL      --interval\n"
        "  MICROAGENT_OUTPUT        --output\n"
        "  MICROAGENT_TARGET_HOST   --target-host\n"
        "  MICROAGENT_TARGET_PORT   --target-port\n"
        "  MICROAGENT_TARGET_PATH   --target-path\n"
        #if WITH_OUTPUT_HTTP_PULL
        "  MICROAGENT_LISTEN_ADDRESS --listen-address\n"
        "  MICROAGENT_LISTEN_PORT   --listen-port\n"
        #endif
        "\n"
        "PID and process name cannot be set together in the same configuration layer.\n"
        "Without process selection, MicroAgent monitors itself.\n"
        "Command-line options override valid environment settings.\n"
        "Invalid environment settings are rejected.\n"
    );
}

static int parse_number(const char *value, uint64_t max, uint64_t *result) {
    if (value == NULL || value[0] == '\0') {
        return -1;
    }

    char *end;
    errno = 0;

    long long number = strtoll(value, &end, 10);

    if (errno != 0 || *end != '\0' || number <= 0 || (uint64_t)number > max) {
        return -1;
    }

    *result = (uint64_t)number;

    return 0;
}

static int parse_string(const char *value, char *buffer, size_t capacity) {
    if (value == NULL) {
        return -1;
    }

    size_t length = strlen(value);

    if (length == 0 || length >= capacity) {
        return -1;
    }

    memcpy(buffer, value, length + 1);

    return 0;
}

static int config_set_pid(config_t *config, const char *value) {
    uint64_t number;

    if (parse_number(value, INT_MAX, &number) != 0) {
        return -1;
    }

    config->pid = (pid_t)number;
    config->process[0] = '\0';

    return 0;
}

static int config_set_process(config_t *config, const char *value) {
    if (parse_string(value, config->process, sizeof(config->process)) != 0) {
        return -1;
    }

    config->pid = 0;

    return 0;
}

static int config_set_interval(config_t *config, const char *value) {
    uint64_t number;

    if (parse_number(value, UINT32_MAX, &number) != 0) {
        return -1;
    }

    config->interval_ms = (uint32_t)number;

    return 0;
}

#if WITH_OUTPUT_HTTP_PUSH
static int parse_ipv6_scope(const char *zone, uint32_t *scope_id) {
    if (*zone == '\0' || strpbrk(zone, "%[]/:") != NULL) {
        return -1;
    }

    if (zone[strspn(zone, "0123456789")] == '\0') {
        uint64_t index;
        char name[IF_NAMESIZE];

        if (parse_number(zone, UINT32_MAX, &index) != 0 || if_indextoname((unsigned int)index, name) == NULL) {
            return -1;
        }

        *scope_id = (uint32_t)index;
    } else {
        *scope_id = if_nametoindex(zone);
        if (*scope_id == 0) {
            return -1;
        }
    }

    return 0;
}
#endif

static int config_set_target_host(config_t *config, const char *value) {
    if (value == NULL) {
        return -1;
    }

    // Reject whitespace and control characters
    for (const unsigned char *p = (const unsigned char *)value; *p != '\0'; p++) {
        if (*p <= 32 || *p == 127) {
            return -1;
        }
    }

    #if WITH_OUTPUT_HTTP_PUSH
        char host[sizeof(config->target_host)];
        if (parse_string(value, host, sizeof(host)) != 0) {
            return -1;
        }

        char *literal = host;
        bool bracketed = host[0] == '[';
        if (bracketed) {
            size_t length = strlen(host);
            if (host[length - 1] != ']') {
                return -1;
            }
            host[length - 1] = '\0';
            literal++;
        }

        http_push_address_t address = {0};
        socklen_t address_length = 0;
        if (strpbrk(literal, "[]/") != NULL) {
            return -1;
        }
        if (bracketed || strchr(literal, ':') != NULL) {
            char *zone = strchr(literal, '%');
            if (zone != NULL) {
                *zone++ = '\0';
                if (parse_ipv6_scope(zone, &address.ipv6.sin6_scope_id) != 0) {
                    return -1;
                }
            }
            if (inet_pton(AF_INET6, literal, &address.ipv6.sin6_addr) != 1 ||
                (IN6_IS_ADDR_LINKLOCAL(&address.ipv6.sin6_addr) && address.ipv6.sin6_scope_id == 0)) {
                return -1;
            }
            address.ipv6.sin6_family = AF_INET6;
            address_length = sizeof(address.ipv6);
        } else if (inet_pton(AF_INET, literal, &address.ipv4.sin_addr) == 1) {
            address.ipv4.sin_family = AF_INET;
            address_length = sizeof(address.ipv4);
        } else if (!WITH_DNS || strchr(literal, '%') != NULL) {
            return -1;
        }

        config->target_address = address;
        config->target_address_length = address_length;
        return parse_string(literal, config->target_host, sizeof(config->target_host));
    #else
        return parse_string(value, config->target_host, sizeof(config->target_host));
    #endif
}

static int config_set_target_port(config_t *config, const char *value) {
    uint64_t number;

    if (parse_number(value, UINT16_MAX, &number) != 0) {
        return -1;
    }

    config->target_port = (uint16_t)number;

    return 0;
}

static int config_set_target_path(config_t *config, const char *value) {
    if (value == NULL || value[0] != '/') {
        return -1;
    }

    for (const unsigned char *p = (const unsigned char *)value; *p != '\0'; p++) {
        if (*p <= 32 || *p == 127 || *p == '#') {
            return -1;
        }
    }

    return parse_string(value, config->target_path, sizeof(config->target_path));
}

#if WITH_OUTPUT_HTTP_PULL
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

    config->listen_address = address;
    config->listen_address_length = length;
    return 0;
}

static int config_set_listen_port(config_t *config, const char *value) {
    uint64_t number;
    if (parse_number(value, UINT16_MAX, &number) != 0) {
        return -1;
    }

    config->listen_port = (uint16_t)number;
    return 0;
}
#endif

static int config_set_output(config_t *config, const char *value) {
    const output_t *selected = output_find(value);
    if (selected == NULL) {
        return -1;
    }

    config->output = selected;
    return 0;
}

int config_init(config_t *config) {
    if (config == NULL) {
        return -1;
    }

    *config = (config_t){0};

    config->pid = getpid();
    config->interval_ms = 1000;
    config->target_port = 8428;

    config->output = output_default();
    #if WITH_OUTPUT_HTTP_PULL
        config->listen_port = 9469;
        if (config_set_listen_address(config, "127.0.0.1") != 0) {
            return -1;
        }
    #endif
    if (config_set_target_host(config, "127.0.0.1") != 0) {
        return -1;
    }
    strcpy(config->target_path, "/api/v1/import/prometheus");

    if (gethostname(config->hostname, sizeof(config->hostname)) != 0) {
        return -1;
    }

    config->hostname[sizeof(config->hostname) - 1] = '\0';

    return 0;
}

int config_load_env(config_t *config) {
    if (config == NULL) {
        return -1;
    }

    const char *pid = getenv("MICROAGENT_PID");
    const char *process = getenv("MICROAGENT_PROCESS");

    if (pid != NULL && process != NULL) {
        return -1;
    }

    if (pid != NULL && config_set_pid(config, pid) != 0) {
        return -1;
    }

    if (process != NULL && config_set_process(config, process) != 0) {
        return -1;
    }

    const char *value;

    value = getenv("MICROAGENT_SERVICE");

    if (value != NULL && parse_string(value, config->service, sizeof(config->service)) != 0) {
        return -1;
    }

    value = getenv("MICROAGENT_INSTANCE");

    if (value != NULL && parse_string(value, config->instance, sizeof(config->instance)) != 0) {
        return -1;
    }

    value = getenv("MICROAGENT_HOSTNAME");

    if (value != NULL && parse_string(value, config->hostname, sizeof(config->hostname)) != 0) {
        return -1;
    }

    value = getenv("MICROAGENT_INTERVAL");

    if (value != NULL && config_set_interval(config, value) != 0) {
        return -1;
    }

    value = getenv("MICROAGENT_TARGET_HOST");

    if (value != NULL && config_set_target_host(config, value) != 0) {
        return -1;
    }

    value = getenv("MICROAGENT_TARGET_PORT");

    if (value != NULL && config_set_target_port(config, value) != 0) {
        return -1;
    }

    value = getenv("MICROAGENT_TARGET_PATH");

    if (value != NULL && config_set_target_path(config, value) != 0) {
        return -1;
    }

    value = getenv("MICROAGENT_OUTPUT");

    if (value != NULL && config_set_output(config, value) != 0) {
        return -1;
    }

#if WITH_OUTPUT_HTTP_PULL
    value = getenv("MICROAGENT_LISTEN_ADDRESS");
    if (value != NULL && config_set_listen_address(config, value) != 0) {
        return -1;
    }

    value = getenv("MICROAGENT_LISTEN_PORT");
    if (value != NULL && config_set_listen_port(config, value) != 0) {
        return -1;
    }
#endif

    return 0;
}

int config_parse(config_t *config, int argc, char **argv) {
    if (config == NULL || argv == NULL) {
        return -1;
    }

    bool pid_specified = false;
    bool process_specified = false;

    for (int i = 1; i < argc; i++) {
        const char *argument = argv[i];

        if (i + 1 >= argc) {
            return -1;
        }

        const char *value = argv[++i];

        if (strcmp(argument, "--pid") == 0) {
            if (process_specified || config_set_pid(config, value) != 0) {
                return -1;
            }

            pid_specified = true;

        } else if (strcmp(argument, "--process") == 0) {
            if (pid_specified || config_set_process(config, value) != 0) {
                return -1;
            }

            process_specified = true;

        } else if (strcmp(argument, "--service") == 0) {
            if (parse_string(value, config->service, sizeof(config->service)) != 0) {
                return -1;
            }

        } else if (strcmp(argument, "--instance") == 0) {
            if (parse_string(value, config->instance, sizeof(config->instance)) != 0) {
                return -1;
            }

        } else if (strcmp(argument, "--hostname") == 0) {
            if (parse_string(value, config->hostname, sizeof(config->hostname)) != 0) {
                return -1;
            }

        } else if (strcmp(argument, "--interval") == 0) {
            if (config_set_interval(config, value) != 0) {
                return -1;
            }

        } else if (strcmp(argument, "--target-host") == 0) {
            if (config_set_target_host(config, value) != 0) {
                return -1;
            }

        } else if (strcmp(argument, "--target-port") == 0) {
            if (config_set_target_port(config, value) != 0) {
                return -1;
            }

        } else if (strcmp(argument, "--target-path") == 0) {
            if (config_set_target_path(config, value) != 0) {
                return -1;
            }

        #if WITH_OUTPUT_HTTP_PULL
        } else if (strcmp(argument, "--listen-address") == 0) {
            if (config_set_listen_address(config, value) != 0) {
                return -1;
            }

        } else if (strcmp(argument, "--listen-port") == 0) {
            if (config_set_listen_port(config, value) != 0) {
                return -1;
            }
        #endif
        } else if (strcmp(argument, "--output") == 0) {
            if (config_set_output(config, value) != 0) {
                return -1;
            }

        } else {
            return -1;
        }
    }

    return 0;
}

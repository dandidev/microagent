#include "config.h"
#include "output.h"

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int config_parse_number(const char *value, uint64_t max, uint64_t *result) {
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

int config_parse_string(const char *value, char *buffer, size_t capacity) {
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

    if (config_parse_number(value, INT_MAX, &number) != 0) {
        return -1;
    }

    config->pid = (pid_t)number;
    config->process[0] = '\0';

    return 0;
}

static int config_set_process(config_t *config, const char *value) {
    if (config_parse_string(value, config->process, sizeof(config->process)) != 0) {
        return -1;
    }

    config->pid = 0;

    return 0;
}

static int config_set_interval(config_t *config, const char *value) {
    uint64_t number;

    if (config_parse_number(value, UINT32_MAX, &number) != 0) {
        return -1;
    }

    config->interval_ms = (uint32_t)number;

    return 0;
}

static int config_set_output(config_t *config, const char *value) {
    const output_t *selected = output_find(value);
    if (selected == NULL) {
        return -1;
    }

    config->output = selected;
    return 0;
}

static int config_set_hostname(config_t *config, const char *value) {
    return config_parse_string(value, config->hostname, sizeof(config->hostname));
}

static int config_set_service(config_t *config, const char *value) {
    return config_parse_string(value, config->service, sizeof(config->service));
}

static int config_set_instance(config_t *config, const char *value) {
    return config_parse_string(value, config->instance, sizeof(config->instance));
}

static const config_option_t common_options[] = {
    {"--pid", "MICROAGENT_PID", "pid", "Monitor a process by PID", NULL, config_set_pid},
    {"--process", "MICROAGENT_PROCESS", "name", "Monitor a process by name", NULL, config_set_process},
    {"--hostname", "MICROAGENT_HOSTNAME", "name", "Override the hostname", NULL, config_set_hostname},
    {"--service", "MICROAGENT_SERVICE", "name", "Set the service name", NULL, config_set_service},
    {"--instance", "MICROAGENT_INSTANCE", "name", "Set the instance name", NULL, config_set_instance},
    {"--interval", "MICROAGENT_INTERVAL", "ms", "Collection interval", "1000", config_set_interval},
    {"--output", "MICROAGENT_OUTPUT", "name", "Output:", NULL, config_set_output},
    {0}
};

typedef struct {
    const config_option_t *option;
    const output_t *const *output;
} option_cursor_t;

static option_cursor_t options_begin(void) {
    return (option_cursor_t){common_options, output_enabled()};
}

static const config_option_t *options_next(option_cursor_t *cursor) {
    while (cursor->option == NULL || cursor->option->cli == NULL) {
        if (*cursor->output == NULL) {
            return NULL;
        }
        cursor->option = (*cursor->output++)->options;
    }

    return cursor->option++;
}

typedef enum {
    PROCESS_SELECTION_NONE,
    PROCESS_SELECTION_PID,
    PROCESS_SELECTION_NAME
} process_selection_t;

static int apply_option(config_t *config, const config_option_t *option, const char *value,
                        process_selection_t *selection) {
    process_selection_t kind = PROCESS_SELECTION_NONE;
    if (option->set == config_set_pid) {
        kind = PROCESS_SELECTION_PID;
    } else if (option->set == config_set_process) {
        kind = PROCESS_SELECTION_NAME;
    }

    if (kind != PROCESS_SELECTION_NONE) {
        if (*selection != PROCESS_SELECTION_NONE && *selection != kind) {
            return -1;
        }
        *selection = kind;
    }
    return option->set(config, value);
}

void config_print_version(void) {
    printf("MicroAgent %s\n", MICROAGENT_VERSION);
}

static void print_help_option(const char *cli, const char *argument, const char *description) {
    int width = printf("  %s", cli);
    if (argument != NULL) {
        width += printf(" <%s>", argument);
    }
    printf("%*s%s", width < 27 ? 27 - width : 1, "", description);
}

void config_print_help(void) {
    puts("Usage: microagent [OPTIONS]\n\nOptions:");

    option_cursor_t cursor = options_begin();
    const config_option_t *option;
    while ((option = options_next(&cursor)) != NULL) {
        bool is_output = option->set == config_set_output;
        const output_t *default_output = is_output ? output_default() : NULL;
        if (is_output && default_output == NULL) {
            puts("  No outputs enabled");
            continue;
        }

        print_help_option(option->cli, option->argument, option->description);
        const char *default_value = option->default_value;
        if (is_output) {
            const output_t *const *outputs = output_enabled();
            const char *separator = " ";
            for (; *outputs != NULL; outputs++) {
                printf("%s%s", separator, (*outputs)->name);
                separator = ", ";
            }
            default_value = default_output->name;
        }
        if (default_value != NULL) {
            printf(" (default: %s)", default_value);
        }
        putchar('\n');
    }

    puts("\nGeneral:");
    print_help_option("--help", NULL, "Show this help and exit");
    putchar('\n');
    print_help_option("--version", NULL, "Show version and exit");
    puts("\n\nEnvironment variables:");

    cursor = options_begin();
    while ((option = options_next(&cursor)) != NULL) {
        printf("  %-26s %s\n", option->environment, option->cli);
    }

    puts("\nPID and process name cannot be set together in the same configuration layer.\n"
         "Without process selection, MicroAgent monitors itself.\n"
         "Command-line options override valid environment settings.\n"
         "Invalid environment settings are rejected.");
}

int config_init(config_t *config) {
    if (config == NULL) {
        return -1;
    }

    *config = (config_t){.pid = getpid(), .output = output_default()};

    option_cursor_t cursor = options_begin();
    const config_option_t *option;
    while ((option = options_next(&cursor)) != NULL) {
        if (option->default_value != NULL && option->set(config, option->default_value) != 0) {
            return -1;
        }
    }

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

    process_selection_t selection = PROCESS_SELECTION_NONE;
    option_cursor_t cursor = options_begin();
    const config_option_t *option;
    while ((option = options_next(&cursor)) != NULL) {
        const char *value = getenv(option->environment);
        if (value != NULL && apply_option(config, option, value, &selection) != 0) {
            return -1;
        }
    }

    return 0;
}

int config_parse(config_t *config, int argc, char **argv) {
    if (config == NULL || argv == NULL) {
        return -1;
    }

    process_selection_t selection = PROCESS_SELECTION_NONE;
    for (int i = 1; i < argc; i += 2) {
        if (i + 1 >= argc) {
            return -1;
        }

        option_cursor_t cursor = options_begin();
        const config_option_t *option;
        while ((option = options_next(&cursor)) != NULL && strcmp(argv[i], option->cli) != 0) {
        }

        if (option == NULL || apply_option(config, option, argv[i + 1], &selection) != 0) {
            return -1;
        }
    }

    return 0;
}

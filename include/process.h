#ifndef PROCESS_H
#define PROCESS_H

#include <stdbool.h>
#include <stdint.h>
#include <sys/types.h>

typedef struct {
    pid_t pid;
    char name[256];
    uint64_t starttime;
    bool by_name;
} process_t;

int process_init(process_t *process, pid_t pid, const char *name);
bool process_is_alive(const process_t *process);
int process_discover(process_t *process);

#endif
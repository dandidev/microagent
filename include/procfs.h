#ifndef PROCFS_H
#define PROCFS_H

#include <stddef.h>
#include <sys/types.h>

int procfs_read_comm(pid_t pid, char *buffer, size_t capacity);

#endif
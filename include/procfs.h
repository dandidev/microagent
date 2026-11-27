#ifndef MICROAGENT_PROCFS_H
#define MICROAGENT_PROCFS_H

#include <stdint.h>
#include <sys/types.h>

int procfs_read_rss(pid_t pid, uint64_t *rss_bytes);

#endif

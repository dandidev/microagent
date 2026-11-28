#ifndef MICROAGENT_PROCFS_H
#define MICROAGENT_PROCFS_H

#include <stdint.h>
#include <sys/types.h>
#include <stddef.h>

#include "metrics.h"

typedef struct {
    uint64_t fd_size;
    uint64_t vm_peak;
    uint64_t vm_size;
    uint64_t vm_lck;
    uint64_t vm_pin;
    uint64_t vm_hwm;
    uint64_t vm_rss;
    uint64_t rss_anon;
    uint64_t rss_file;
    uint64_t rss_shmem;
    uint64_t vm_data;
    uint64_t vm_stk;
    uint64_t vm_exe;
    uint64_t vm_lib;
    uint64_t vm_pte;
    uint64_t vm_swap;
    uint64_t hugetlb_pages;
    uint64_t threads;
    uint64_t voluntary_ctxt_switches;
    uint64_t nonvoluntary_ctxt_switches;

    uint32_t valid;
} procfs_status_t;

typedef struct {
    const char *name;
    size_t length;
    metric_id_t metric_id;
} field_desc_t;

typedef struct {
    size_t position;
    metric_id_t metric_id;
} stat_field_desc_t;

extern const field_desc_t fields[];
extern const size_t field_count;

int procfs_read_status(pid_t pid, metrics_t *metrics);
int procfs_read_stat(pid_t pid, metrics_t *metrics);
int procfs_read_comm(pid_t pid, char *buffer, size_t capacity);

#endif
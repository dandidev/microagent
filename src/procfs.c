#include "procfs.h"

#include <stdio.h>
#include <string.h>
#include <inttypes.h>

const field_desc_t fields[] = {
    {"FDSize:", 7, offsetof(procfs_status_t, fd_size), 1, "fd_size"},
    {"VmPeak:", 7, offsetof(procfs_status_t, vm_peak), 1024, "vm_peak_bytes"},
    {"VmSize:", 7, offsetof(procfs_status_t, vm_size), 1024, "vm_size_bytes"},
    {"VmLck:", 6, offsetof(procfs_status_t, vm_lck), 1024, "vm_lck_bytes"},
    {"VmPin:", 6, offsetof(procfs_status_t, vm_pin), 1024, "vm_pin_bytes"},
    {"VmHWM:", 6, offsetof(procfs_status_t, vm_hwm), 1024, "vm_hwm_bytes"},
    {"VmRSS:", 6, offsetof(procfs_status_t, vm_rss), 1024, "vm_rss_bytes"},
    {"RssAnon:", 8, offsetof(procfs_status_t, rss_anon), 1024, "rss_anon_bytes"},
    {"RssFile:", 8, offsetof(procfs_status_t, rss_file), 1024, "rss_file_bytes"},
    {"RssShmem:", 9, offsetof(procfs_status_t, rss_shmem), 1024, "rss_shmem_bytes"},
    {"VmData:", 7, offsetof(procfs_status_t, vm_data), 1024, "vm_data_bytes"},
    {"VmStk:", 6, offsetof(procfs_status_t, vm_stk), 1024, "vm_stk_bytes"},
    {"VmExe:", 6, offsetof(procfs_status_t, vm_exe), 1024, "vm_exe_bytes"},
    {"VmLib:", 6, offsetof(procfs_status_t, vm_lib), 1024, "vm_lib_bytes"},
    {"VmPTE:", 6, offsetof(procfs_status_t, vm_pte), 1024, "vm_pte_bytes"},
    {"VmSwap:", 7, offsetof(procfs_status_t, vm_swap), 1024, "vm_swap_bytes"},
    {"HugetlbPages:", 13, offsetof(procfs_status_t, hugetlb_pages), 1024, "hugetlb_bytes"},
    {"Threads:", 8, offsetof(procfs_status_t, threads), 1, "threads"},
    {"voluntary_ctxt_switches:", 24, offsetof(procfs_status_t, voluntary_ctxt_switches), 1, "voluntary_context_switches"},
    {"nonvoluntary_ctxt_switches:", 27, offsetof(procfs_status_t, nonvoluntary_ctxt_switches), 1, "nonvoluntary_context_switches"}
};

const size_t field_count = sizeof(fields) / sizeof(fields[0]);

int procfs_read_status(pid_t pid, procfs_status_t *status)
{
    if (pid <= 0 || status == NULL)
        return -1;

    *status = (procfs_status_t){0};

    char path[128];
    char line[256];
    uint64_t value;
    size_t next = 0;

    int n = snprintf(path, sizeof(path), "/proc/%ld/status", (long)pid);

    if (n < 0 || (size_t)n >= sizeof(path)) {
        return -1;
    }

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        return -1;
    }

    while (next < field_count && fgets(line, sizeof(line), fp)) {

        size_t i = next;

        while (i < field_count && strncmp(line, fields[i].name, fields[i].offset) != 0) {
            i++;
        }

        if (i < field_count) {

            if (sscanf(line + fields[i].offset, "%" SCNu64, &value) == 1 
                    && value <= UINT64_MAX / fields[i].multiplier) {

                uint64_t *target = (uint64_t *) ((unsigned char *)status + fields[i].struct_offset);
                *target = value * fields[i].multiplier;
                status->valid |= (1u << i);
            }

            next = i + 1;
        }
    }

    int read_error = ferror(fp);
    int close_error = fclose(fp);

    return (!read_error && !close_error && status->valid) ? 0 : -1;
}
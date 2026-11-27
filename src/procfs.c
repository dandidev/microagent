#include "procfs.h"

#include <stdio.h>
#include <string.h>
#include <inttypes.h>

int procfs_read_status(pid_t pid, procfs_status_t *status)
{
    if (pid <= 0 || status == NULL)
        return -1;

    *status = (procfs_status_t){0};

    const field_desc_t fields[] = {
        {"FDSize:", 7, &status->fd_size, 1},
        {"VmPeak:", 7, &status->vm_peak, 1024},
        {"VmSize:", 7, &status->vm_size, 1024},
        {"VmLck:", 6, &status->vm_lck, 1024},
        {"VmPin:", 6, &status->vm_pin, 1024},
        {"VmHWM:", 6, &status->vm_hwm, 1024},
        {"VmRSS:", 6, &status->vm_rss, 1024},
        {"RssAnon:", 8, &status->rss_anon, 1024},
        {"RssFile:", 8, &status->rss_file, 1024},
        {"RssShmem:", 9, &status->rss_shmem, 1024},
        {"VmData:", 7, &status->vm_data, 1024},
        {"VmStk:", 6, &status->vm_stk, 1024},
        {"VmExe:", 6, &status->vm_exe, 1024},
        {"VmLib:", 6, &status->vm_lib, 1024},
        {"VmPTE:", 6, &status->vm_pte, 1024},
        {"VmSwap:", 7, &status->vm_swap, 1024},
        {"HugetlbPages:", 13, &status->hugetlb_pages, 1024},
        {"Threads:", 8, &status->threads, 1},
        {"voluntary_ctxt_switches:", 24, &status->voluntary_ctxt_switches, 1},
        {"nonvoluntary_ctxt_switches:", 27, &status->nonvoluntary_ctxt_switches, 1}
    };

    const size_t count = sizeof(fields) / sizeof(fields[0]);

    char path[128];
    char line[256];
    uint64_t value;
    size_t next = 0;

    int n = snprintf(path, sizeof(path),
                     "/proc/%ld/status", (long)pid);

    if (n < 0 || (size_t)n >= sizeof(path)) {
        return -1;
    }

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        return -1;
    }

    while (next < count && fgets(line, sizeof(line), fp)) {

        size_t i = next;

        while (i < count &&
               strncmp(line, fields[i].name,
                       fields[i].offset) != 0) {
            i++;
        }

        if (i < count) {

            if (sscanf(line + fields[i].offset, "%" SCNu64, &value) == 1 
                    && value <= UINT64_MAX / fields[i].multiplier) {

                *fields[i].target = value * fields[i].multiplier;
                status->valid |= (1u << i);
            }

            next = i + 1;
        }
    }

    int read_error = ferror(fp);
    int close_error = fclose(fp);

    return (!read_error && !close_error && status->valid) ? 0 : -1;
}

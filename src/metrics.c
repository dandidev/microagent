#include <unistd.h>
#include <stddef.h>

#include "metrics.h"

static long ticks_per_second;

const metric_desc_t metric_defs[METRIC_COUNT] = {
    [METRIC_FD_SIZE] = {"fd_size", METRIC_VALUE, METRIC_UNIT_NONE},
    [METRIC_VM_PEAK] = {"vm_peak_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_SIZE] = {"vm_size_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_LCK] = {"vm_lck_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_PIN] = {"vm_pin_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_HWM] = {"vm_hwm_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_RSS] = {"vm_rss_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_RSS_ANON] = {"rss_anon_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_RSS_FILE] = {"rss_file_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_RSS_SHMEM] = {"rss_shmem_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_DATA] = {"vm_data_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_STK] = {"vm_stk_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_EXE] = {"vm_exe_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_LIB] = {"vm_lib_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_PTE] = {"vm_pte_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_VM_SWAP] = {"vm_swap_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_HUGETLB] = {"hugetlb_bytes", METRIC_VALUE, METRIC_UNIT_KILOBYTES},
    [METRIC_THREADS] = {"threads", METRIC_VALUE, METRIC_UNIT_NONE},
    [METRIC_VOLUNTARY_CTXT_SWITCHES] = {"voluntary_context_switches", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_NONVOLUNTARY_CTXT_SWITCHES] = {"nonvoluntary_context_switches", METRIC_COUNTER, METRIC_UNIT_NONE},

    [METRIC_MINOR_FAULTS] = {"minor_page_faults_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_MAJOR_FAULTS] = {"major_page_faults_total", METRIC_COUNTER, METRIC_UNIT_NONE},
    [METRIC_CPU_USER] = {"cpu_user_seconds_total", METRIC_COUNTER, METRIC_UNIT_TICKS},
    [METRIC_CPU_SYSTEM] = {"cpu_system_seconds_total", METRIC_COUNTER, METRIC_UNIT_TICKS},
    [METRIC_PROCESS_START] = {"process_start_seconds", METRIC_VALUE, METRIC_UNIT_TICKS}
};

int metrics_init(void) {
    ticks_per_second = sysconf(_SC_CLK_TCK);

    if (ticks_per_second <= 0) {
        return -1;
    }

    return 0;
}

int metrics_normalize(metrics_t *metrics) {
    for (size_t i = 0; i < METRIC_COUNT; i++) {
        if (metrics->valid & (1ULL << i)) {
            uint64_t value = metrics->values[i];

            switch (metric_defs[i].unit) {
                case METRIC_UNIT_KILOBYTES:
                    if (value > UINT64_MAX / 1024) {
                        return -1;
                    }

                    metrics->values[i] = value * 1024;
                    break;

                case METRIC_UNIT_TICKS:
                    if (ticks_per_second <= 0 ||
                        value > UINT64_MAX / 1000000000ULL) {
                        return -1;
                    }

                    metrics->values[i] =
                        value * 1000000000ULL / ticks_per_second;
                    break;

                case METRIC_UNIT_NONE:
                    break;
            }
        }
    }

    return 0;
}

int metric_source_init(metric_source_t *source, pid_t pid) {
    if (source == NULL || pid <= 0) {
        return -1;
    }

    source->pid = pid;

    if (gethostname(source->host, sizeof(source->host)) != 0) {
        return -1;
    }

    source->host[sizeof(source->host) - 1] = '\0';
    source->process[0] = '\0';

    return 0;
}
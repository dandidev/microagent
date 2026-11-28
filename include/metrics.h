#ifndef METRICS_H
#define METRICS_H

#include <stdint.h>
#include <sys/types.h>

typedef enum {
    METRIC_FD_SIZE,
    METRIC_VM_PEAK,
    METRIC_VM_SIZE,
    METRIC_VM_LCK,
    METRIC_VM_PIN,
    METRIC_VM_HWM,
    METRIC_VM_RSS,
    METRIC_RSS_ANON,
    METRIC_RSS_FILE,
    METRIC_RSS_SHMEM,
    METRIC_VM_DATA,
    METRIC_VM_STK,
    METRIC_VM_EXE,
    METRIC_VM_LIB,
    METRIC_VM_PTE,
    METRIC_VM_SWAP,
    METRIC_HUGETLB,
    METRIC_THREADS,
    METRIC_VOLUNTARY_CTXT_SWITCHES,
    METRIC_NONVOLUNTARY_CTXT_SWITCHES,

    METRIC_MINOR_FAULTS,
    METRIC_MAJOR_FAULTS,
    METRIC_CPU_USER,
    METRIC_CPU_SYSTEM,
    METRIC_PROCESS_START,

    METRIC_COUNT
} metric_id_t;

typedef struct {
    uint64_t values[METRIC_COUNT];
    uint64_t valid;
} metrics_t;

_Static_assert(METRIC_COUNT <= 64, "Metric count exceeds validity mask capacity");

typedef enum {
    METRIC_VALUE,
    METRIC_COUNTER
} metric_type_t;

typedef enum {
    METRIC_UNIT_NONE,
    METRIC_UNIT_KILOBYTES,
    METRIC_UNIT_TICKS
} metric_unit_t;

typedef struct {
    const char *name;
    metric_type_t type;
    metric_unit_t unit;
} metric_desc_t;

extern const metric_desc_t metric_defs[METRIC_COUNT];

typedef struct {
    char host[256];
    char process[256];
    pid_t pid;
} metric_source_t;

int metrics_init(void);
int metrics_normalize(metrics_t *metrics);
int metric_source_init(metric_source_t *source, pid_t pid);

#endif
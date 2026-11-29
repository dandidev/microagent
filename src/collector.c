#include "collector.h"

#if WITH_STATUS
#include "collector_status.h"
#endif

#if WITH_STAT
#include "collector_stat.h"
#endif

#if WITH_IO
#include "collector_io.h"
#endif

#if WITH_FD
#include "collector_fd.h"
#endif

const collector_t *const collectors[] = {
#if WITH_STATUS
    &collector_status,
#endif

#if WITH_STAT
    &collector_stat,
#endif

#if WITH_IO
    &collector_io,
#endif

#if WITH_FD
    &collector_fd,
#endif

    NULL
};

const size_t collector_count = sizeof(collectors) / sizeof(collectors[0]) - 1;
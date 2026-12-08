#ifndef MICROAGENT_SIGNALS_H
#define MICROAGENT_SIGNALS_H

#include <stdbool.h>
#include <time.h>

int signals_init(void);
bool signals_running(void);
int signals_wait_until(const struct timespec *deadline);

#endif
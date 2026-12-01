#include "log.h"

#include <stdio.h>
#include <stdarg.h>

static void log_write(const char *level, const char *format, va_list args) {
    fprintf(stderr, "[%s] ", level);
    vfprintf(stderr, format, args);
    fputc('\n', stderr);
}

void log_error(const char *format, ...) {
    va_list args;

    va_start(args, format);
    log_write("ERROR", format, args);
    va_end(args);
}

#if LOG_LEVEL >= LOG_LEVEL_WARN
void log_warn(const char *format, ...) {
    va_list args;

    va_start(args, format);
    log_write("WARN", format, args);
    va_end(args);
}
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
void log_info(const char *format, ...) {
    va_list args;

    va_start(args, format);
    log_write("INFO", format, args);
    va_end(args);
}
#endif

#if LOG_LEVEL >= LOG_LEVEL_DEBUG
void log_debug(const char *format, ...) {
    va_list args;

    va_start(args, format);
    log_write("DEBUG", format, args);
    va_end(args);
}
#endif
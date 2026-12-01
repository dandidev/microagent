#ifndef LOG_H
#define LOG_H

#define LOG_LEVEL_ERROR 0
#define LOG_LEVEL_WARN  1
#define LOG_LEVEL_INFO  2
#define LOG_LEVEL_DEBUG 3

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO
#endif

void log_error(const char *format, ...);

#if LOG_LEVEL >= LOG_LEVEL_WARN
void log_warn(const char *format, ...);
#else
#define log_warn(...) ((void)0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
void log_info(const char *format, ...);
#else
#define log_info(...) ((void)0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_DEBUG
void log_debug(const char *format, ...);
#else
#define log_debug(...) ((void)0)
#endif

#endif
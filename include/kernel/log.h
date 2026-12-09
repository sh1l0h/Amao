#ifndef _AMAO_LOG_H_
#define _AMAO_LOG_H_

#include <kernel/cdefs.h>
#include <stdarg.h>

#ifndef LOG_PREFIX
#define LOG_PREFIX LOG_PREFIX_DEFAULT
#endif

enum log_level {
        LOG_ERR,
        LOG_WARN,
        LOG_INFO,
        LOG_DEBUG
};

void log_init();

PRINTLIKE(3, 0) void log(enum log_level lvl, const char *restrict prefix,
                         const char *restrict fmt, va_list ap);

static inline PRINTLIKE(1, 2) void log_err(const char *restrict fmt, ...)
{
        va_list ap;

        va_start(ap, fmt);
        log(LOG_ERR, LOG_PREFIX, fmt, ap);
        va_end(ap);
}

static inline PRINTLIKE(1, 2) void log_warn(const char *restrict fmt, ...)
{
        va_list ap;

        va_start(ap, fmt);
        log(LOG_WARN, LOG_PREFIX, fmt, ap);
        va_end(ap);
}

static inline PRINTLIKE(1, 2) void log_info(const char *restrict fmt, ...)
{
        va_list ap;

        va_start(ap, fmt);
        log(LOG_INFO, LOG_PREFIX, fmt, ap);
        va_end(ap);
}

static inline PRINTLIKE(1, 2) void log_debug(const char *restrict fmt, ...)
{
        va_list ap;

        va_start(ap, fmt);
        log(LOG_DEBUG, LOG_PREFIX, fmt, ap);
        va_end(ap);
}

#endif

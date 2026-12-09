#include <kernel/log.h>

#include <arch/bootcon.h>
#include <kernel/printf.h>

#define LOG_BUFFER_SIZE 128

static const char *log_level_str[] = {
        [LOG_ERR]   = "ERROR",
        [LOG_WARN]  = "WARN",
        [LOG_INFO]  = "INFO",
        [LOG_DEBUG] = "DEBUG",
};

static void log_putc(int c, void *arg)
{
        (void)arg;
        bootcon_putc((char)c);
}

void log_init()
{
        bootcon_init();
}

void log(enum log_level lvl, const char *restrict prefix,
         const char *restrict fmt, va_list ap)
{
        char buf[LOG_BUFFER_SIZE];

        kvsnprintf(buf, LOG_BUFFER_SIZE, fmt, ap);
        kformat(log_putc, NULL, "%-5s %s: %s\n", log_level_str[lvl], prefix,
                buf);
}

#include <kern/panic.h>

#include <arch/cpu.h>
#include <kern/log.h>
#include <stdarg.h>

static bool panicking;

void panic_without_msg()
{
        cpu_intr_disable();
        if (panicking)
                cpu_halt();
        panicking = true;

        cpu_halt();
}

void panic(const char *fmt, ...)
{
        va_list ap;

        cpu_intr_disable();
        if (panicking)
                cpu_halt();
        panicking = true;

        va_start(ap, fmt);
        log(LOG_ERR, LOG_PREFIX, fmt, ap);
        va_end(ap);

        cpu_halt();
}

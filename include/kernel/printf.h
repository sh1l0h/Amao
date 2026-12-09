#ifndef _AMAO_PRINTF_H_
#define _AMAO_PRINTF_H_

#include <kernel/cdefs.h>
#include <kernel/types.h>
#include <stdarg.h>

typedef void (*putc_fn)(int c, void *arg);


PRINTLIKE(3, 0) usize kvformat(putc_fn putc, void *restrict arg,
                               const char *restrict fmt, va_list ap);
PRINTLIKE(3, 4) usize kformat(putc_fn putc, void *restrict arg,
                              const char *restrict fmt, ...);

PRINTLIKE(3, 0) int kvsnprintf(char *restrict str, usize size,
                              const char *restrict fmt, va_list ap);
PRINTLIKE(3, 4) int ksnprintf(char *restrict str, usize size,
                              const char *restrict fmt, ...);

#endif

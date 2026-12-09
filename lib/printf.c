#include <kernel/printf.h>

#define NANOPRINTF_USE_FIELD_WIDTH_FORMAT_SPECIFIERS   1
#define NANOPRINTF_USE_PRECISION_FORMAT_SPECIFIERS     0
#define NANOPRINTF_USE_FLOAT_FORMAT_SPECIFIERS         0
#define NANOPRINTF_USE_FLOAT_HEX_FORMAT_SPECIFIERA     0
#define NANOPRINTF_USE_FLOAT_SCI_FORMAT_SPECIFIER      0
#define NANOPRINTF_USE_FLOAT_SHORTEST_FORMAT_SPECIFIER 0
#define NANOPRINTF_USE_FLOAT_FORMAT_SPECIFIERS         0
#define NANOPRINTF_USE_SMALL_FORMAT_SPECIFIERS         1
#define NANOPRINTF_USE_LARGE_FORMAT_SPECIFIERS         1
#define NANOPRINTF_USE_FIXED_WIDTH_FORMAT_SPECIFIERS   1
#define NANOPRINTF_USE_BINARY_FORMAT_SPECIFIERS        1
#define NANOPRINTF_USE_WRITEBACK_FORMAT_SPECIFIERS     0
#define NANOPRINTF_USE_ALT_FORM_FLAG                   1
#define NANOPRINTF_USE_FLOAT_SINGLE_PRECISION          0
#define NANOPRINTF_USE_DIVISION_FREE_CONVERSION        0
#define NANOPRINTF_IMPLEMENTATION
#include "nanoprintf.h"

usize kvformat(putc_fn putc, void *restrict arg,
               const char *restrict fmt, va_list ap)
{
        return (usize)npf_vpprintf(putc, arg, fmt, ap);
}

usize kformat(putc_fn putc, void *restrict arg,
              const char *restrict fmt, ...)
{
        usize res;
        va_list ap;

        va_start(ap, fmt);
        res = kvformat(putc, arg, fmt, ap);
        va_end(ap);
        return res;
}

int kvsnprintf(char *restrict str, usize size,
              const char *restrict fmt, va_list ap)
{
        return (usize)npf_vsnprintf(str, size, fmt, ap);
}

int ksnprintf(char *restrict str, usize size, const char *restrict fmt, ...)
{
        int res;
        va_list ap;

        va_start(ap, fmt);
        res = kvsnprintf(str, size, fmt, ap);
        va_end(ap);
        return res;
}

#ifndef _AMAO_PANIC_H_
#define _AMAO_PANIC_H_

#include <kernel/cdefs.h>

[[noreturn]] PRINTLIKE(1, 2) void panic(const char *fmt, ...);

#define BUG_ON(cond)                                                          \
        do {                                                                  \
                if (cond)                                                     \
                        panic("BUG: %s at %s:%d", #cond, __FILE__, __LINE__); \
        } while (0)

#endif

#ifndef _ARCH_PORTIO_H_
#define _ARCH_PORTIO_H_

#include <kernel/types.h>

static inline void outb(u16 port, u8 val)
{
        asm volatile ("outb %b0, %w1"
                      :
                      : "a"(val), "Nd"(port)
                      : "memory");
}

static inline u8 inb(u16 port)
{
        u8 ret;

        asm volatile ("inb %w1, %b0"
                      : "=a"(ret)
                      : "Nd"(port)
                      : "memory");
        return ret;
}

#endif

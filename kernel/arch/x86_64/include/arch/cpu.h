#ifndef _AMAO_ARCH_CPU_H_
#define _AMAO_ARCH_CPU_H_

#include <arch/types.h>

[[noreturn]] static inline void cpu_halt()
{
        for (;;)
                asm volatile ("cli; hlt");
}

static inline void cpu_intr_disable()
{
        asm volatile ("cli" ::: "memory");
}

static inline void tlb_flush_page(vaddr va)
{
        asm volatile("invlpg (%0)" :: "r"(va) : "memory");
}

#endif

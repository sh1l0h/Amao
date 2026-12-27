#ifndef _AMAO_ARCH_CPU_H_
#define _AMAO_ARCH_CPU_H_

#include <arch/types.h>

[[noreturn]] static inline void cpu_halt()
{
        for (;;)
                __asm__ volatile("cli; hlt");
}

static inline void cpu_intr_disable()
{
        __asm__ volatile("cli" ::: "memory");
}

static inline void tlb_flush_page(vaddr va)
{
        __asm__ volatile("invlpg (%0)" :: "r"(va) : "memory");
}

#endif

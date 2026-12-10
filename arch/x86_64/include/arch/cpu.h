#ifndef _AMAO_ARCH_CPU_H_
#define _AMAO_ARCH_CPU_H_

[[noreturn]] static inline void cpu_halt()
{
        for (;;)
                __asm__ volatile("cli; hlt");
}

static inline void cpu_intr_disable()
{
        __asm__ volatile("cli" ::: "memory");
}

#endif

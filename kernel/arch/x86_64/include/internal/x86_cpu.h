#ifndef _AMAO_X86_CPU_H_
#define _AMAO_X86_CPU_H_

#include <lib/bits.h>
#include <lib/types.h>

#define MSR_PAT   0x277
#define PAT_VALUE 0x0007010600070106UL

#define MSR_EFER  0xC0000080
#define EFER_NXE  BIT(11)

#define CPUID_LEAF_EXT_FEATURE 0x80000001
#define CPUID_EXT_NX           BIT(20)
#define CPUID_EXT_1G_PAGES     BIT(26)

#define CR0_WP  BIT(16)
#define CR4_PGE BIT(7)

extern u32 cpu_ext_features;

void x86_cpu_init();

static inline u64 x86_cpu_rdmsr(u32 msr)
{
        u32 low, high;

        asm volatile ("rdmsr" : "=a"(low), "=d"(high) : "c"(msr));
        return ((u64)high << 32) | low;
}

static inline void x86_cpu_wrmsr(u32 msr, u64 val)
{
        asm volatile ("wrmsr" :: "c"(msr), "a"((u32)val), "d"((u32)(val >> 32))
                      : "memory");
}

static inline void x86_cpu_cpuid(u32 leaf, u32 *a, u32 *b, u32 *c, u32 *d)
{
        asm volatile ("cpuid" : "=a"(*a), "=b"(*b), "=c"(*c), "=d"(*d)
                      : "a"(leaf), "c"(0));
}

static inline u64 x86_cpu_read_cr0()
{
        u64 val;

        asm volatile ("mov %%cr0, %0" : "=r"(val));
        return val;
}

static inline void x86_cpu_write_cr0(u64 val)
{
        asm volatile ("mov %0, %%cr0" :: "r"(val) : "memory");
}

static inline u64 x86_cpu_read_cr2()
{
        u64 val;

        asm volatile ("mov %%cr2, %0" : "=r"(val));
        return val;
}

static inline u64 x86_cpu_read_cr3()
{
        u64 val;

        asm volatile ("mov %%cr3, %0" : "=r"(val));
        return val;
}

static inline u64 x86_cpu_read_cr4()
{
        u64 val;

        asm volatile ("mov %%cr4, %0" : "=r"(val));
        return val;
}

static inline void x86_cpu_write_cr4(u64 val)
{
        asm volatile ("mov %0, %%cr4" :: "r"(val) : "memory");
}

static inline void x86_cpu_init_pat()
{
        x86_cpu_wrmsr(MSR_PAT, PAT_VALUE);
}

static inline bool x86_cpu_has_1g_pages()
{
        return cpu_ext_features & CPUID_EXT_1G_PAGES;
}

#endif

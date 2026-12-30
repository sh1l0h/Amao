#include <internal/x86_cpu.h>

#include <kern/panic.h>

u32 cpu_ext_features;

void x86_cpu_init()
{
        u32 a, b, c, d;

        x86_cpu_cpuid(CPUID_LEAF_EXT_FEATURE, &a, &b, &c, &d);
        cpu_ext_features = d;

        if (!(cpu_ext_features & CPUID_EXT_NX))
                panic("cpu has no no-execute support!");

        x86_cpu_wrmsr(MSR_EFER, x86_cpu_rdmsr(MSR_EFER) | EFER_NXE);
        x86_cpu_write_cr0(x86_cpu_read_cr0() | CR0_WP);
        x86_cpu_write_cr4(x86_cpu_read_cr4() & ~CR4_PGE);
}

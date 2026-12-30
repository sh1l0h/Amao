#include <kernel/init.h>

#include <internal/x86_cpu.h>

#include "gdt.h"
#include "idt.h"

void arch_early_init()
{
        x86_cpu_init();
        gdt_init();
        idt_init();
}

void arch_init()
{
        x86_cpu_write_cr4(x86_cpu_read_cr4() | CR4_PGE);
}

void arch_init_mem_attr()
{
        x86_cpu_init_pat();
}

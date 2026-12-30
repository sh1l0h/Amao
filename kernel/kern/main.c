#include <arch/cpu.h>
#include <arch/page_size.h>
#include <internal/x86_cpu.h>
#include <boot/boot.h>
#include <kern/log.h>
#include <kernel/init.h>
#include <mm/frame.h>
#include <mm/memmap.h>
#include <mm/pm.h>

void kmain()
{
        log_init();

        arch_early_init();

        boot_memmap_init();
        memmap_set(0, PAGE_SIZE, MEMMAP_RESERVED);

        frame_init();
        memmap_print();

        log_info("before cr3: %lx", x86_cpu_read_cr3());
        pm_init();
        log_info("after cr3: %lx", x86_cpu_read_cr3());
        log_info("it worked");

        arch_init();

        for (;;)
                cpu_halt();
}

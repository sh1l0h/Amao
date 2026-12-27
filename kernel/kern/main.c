#include <arch/cpu.h>
#include <arch/page_size.h>
#include <boot/boot.h>
#include <kern/log.h>
#include <kernel/init.h>
#include <mm/memmap.h>

void kmain()
{
        log_init();

        boot_memmap_init();
        memmap_set(0, PAGE_SIZE, MEMMAP_RESERVED);
        memmap_print();

        arch_early_init();
        log_info("yay");

        *(volatile char *)0x0;
        for (;;)
                cpu_halt();
}

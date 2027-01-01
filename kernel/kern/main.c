#include <arch/cpu.h>
#include <arch/page_size.h>
#include <boot/boot.h>
#include <kern/log.h>
#include <kernel/init.h>
#include <mm/frame.h>
#include <mm/memmap.h>
#include <mm/pm.h>
#include <mm/kstack.h>
#include <lib/string.h>
#include <kern/panic.h>

void kmain()
{
        log_init();

        arch_early_init();

        boot_memmap_init();
        memmap_set(0, PAGE_SIZE, MEMMAP_RESERVED);

        frame_init();
        memmap_print();

        pm_init();

        arch_init();

        void *a, *b, *c;

        BUG_ON(kstack_alloc(&a));
        BUG_ON(kstack_alloc(&b));
        log_info("alloced");

        memset((u8*)a - KSTACK_SIZE, 0xaa, KSTACK_SIZE);
        memset((u8*)b - KSTACK_SIZE, 0xbb, KSTACK_SIZE);
        log_info("set");

        for (usize i = 1; i < KSTACK_SIZE; i++) {
                BUG_ON(((u8*)a)[-(isize)i] != 0xaa);
                BUG_ON(((u8*)b)[-(isize)i] != 0xbb);
        }
        log_info("checked");

        kstack_free(a);
        BUG_ON(kstack_alloc(&c));
        BUG_ON(c != a);

        log_info("all good!");

        for (;;)
                cpu_halt();
}

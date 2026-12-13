#include <arch/page_size.h>
#include <kernel/boot.h>
#include <kernel/log.h>
#include <kernel/memmap.h>

static void early_init()
{
        log_init();

        boot_memmap_init();
        memmap_set(0, PAGE_SIZE, MEMMAP_RESERVED);
        memmap_print();
}

void kmain()
{
        paddr addr;

        early_init();
        log_info("");
        (void)memmap_steal_frames(10, &addr);
        memmap_print();
}

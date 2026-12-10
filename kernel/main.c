#include <kernel/log.h>
#include <kernel/boot.h>
#include <kernel/memmap.h>

static void early_init()
{
        log_init();
        boot_memmap_init();
}

void kmain()
{
        early_init();
        memmap_seal();
        memmap_print();
}

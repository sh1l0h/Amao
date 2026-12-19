#ifndef _AMAO_BOOT_H_
#define _AMAO_BOOT_H_

#include <arch/types.h>

void boot_memmap_init();
void *boot_phys_to_virt(paddr pa);

#endif

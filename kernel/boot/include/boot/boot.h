#ifndef _AMAO_BOOT_H_
#define _AMAO_BOOT_H_

#include <arch/types.h>

void boot_memmap_init();
void *boot_pa_to_va(paddr pa);
paddr boot_get_kern_base_pa();
paddr boot_get_kern_end_pa();

#endif

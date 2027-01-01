#ifndef _AMAO_KSTACK_H_
#define _AMAO_KSTACK_H_

#include <arch/page_size.h>
#include <lib/err.h>

#define KSTACK_PAGES 4
#define KSTACK_SIZE (KSTACK_PAGES * PAGE_SIZE)

err_t kstack_alloc(void **out);
void kstack_free(void *top);

#endif

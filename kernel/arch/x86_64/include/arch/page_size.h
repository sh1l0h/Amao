#ifndef _AMAO_ARCH_PAGE_SIZE_H_
#define _AMAO_ARCH_PAGE_SIZE_H_

#include <lib/const.h>
#include <lib/bits.h>

#define PAGE_SHIFT 12
#define PAGE_SIZE  BIT(PAGE_SHIFT)
#define PAGE_MASK  (PAGE_SIZE - 1)

#endif

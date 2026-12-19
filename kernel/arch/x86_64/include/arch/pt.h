#ifndef _AMAO_ARCH_PT_H_
#define _AMAO_ARCH_PT_H_

/*
 * Definitions with suffix x86 are privite to this header and not for use in
 * generic code.
 */

#include <lib/bits.h>

typedef struct pt_entry { u64 val; } pt_entry_t;

#define PTE_SHIFT 3 /* log2(sizeof(pt_entry_t)) */
static_assert(sizeof(pt_entry_t) == BIT(PTE_SHIFT));

/* log2(PAGE_SIZE / sizeof(pt_entry_t)) */
#define PTES_PER_PAGE_SHIFT (PAGE_SHIFT - PTE_SHIFT)
#define PTES_PER_PAGE       BIT(PTES_PER_PAGE_SHIFT)

#define PT_LEVELS 4

#define

static inline pt_entry_t pt_empty()
{
        return (pt_entry_t){ 0 };
}

static inline pt_entry_t pt_load(pt_entry_t *slot)
{
        return ATOMIC_LOAD(slot);
}

static inline void pt_store(pt_entry_t *slot, pt_entry_t pte)
{
        ATOMIC_STORE(slot, pte);
}

#endif

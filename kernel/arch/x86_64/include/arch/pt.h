#ifndef _AMAO_ARCH_PT_H_
#define _AMAO_ARCH_PT_H_

#include <arch/page_size.h>
#include <internal/x86_cpu.h>
#include <internal/x86_pt.h>
#include <kern/panic.h>
#include <kernel/prot.h>
#include <lib/align.h>
#include <lib/atomic.h>
#include <lib/bits.h>

typedef struct pt_entry { u64 val; } pt_entry_t;

#define PTE_SHIFT 3 /* log2(sizeof(pt_entry_t)) */
static_assert(sizeof(pt_entry_t) == BIT(PTE_SHIFT));

/* log2(PAGE_SIZE / sizeof(pt_entry_t)) */
#define PTES_PER_PAGE_SHIFT (PAGE_SHIFT - PTE_SHIFT)
#define PTES_PER_PAGE       BIT(PTES_PER_PAGE_SHIFT)

#define PT_LEVELS 4

static inline bool pt_level_can_have_leaf(unsigned int lvl)
{
        return lvl <= (x86_cpu_has_1g_pages() ? 2 : 1);
}

/* how far to shift an address to get this level's index */
static inline usize pt_level_shift(unsigned int lvl)
{
        return PAGE_SHIFT + lvl * PTES_PER_PAGE_SHIFT;
}

/* how many bytes an entry in this level spans */
static inline usize pt_level_span(unsigned int lvl)
{
        return BIT(pt_level_shift(lvl));
}

static inline pt_entry_t pt_empty()
{
        return (pt_entry_t){ 0 };
}

static inline pt_entry_t pt_load(pt_entry_t *slot)
{
        return (pt_entry_t){ ATOMIC_LOAD(&slot->val) };
}

static inline void pt_store(pt_entry_t *slot, pt_entry_t pte)
{
        ATOMIC_STORE(&slot->val, pte.val);
}

static inline pt_entry_t pt_make_table(paddr pa, bool user)
{
        u64 result;

        BUG_ON(pa & ~X86_PT_ADDR_MASK);

        result = (u64)pa;

        result |= X86_PT_P;
        result |= X86_PT_RW;
        if (user)
                result |= X86_PT_U;

        return (pt_entry_t){ result };
}

static inline pt_entry_t pt_make_leaf(paddr pa, unsigned int lvl,
                                      enum mem_prot prot, enum mem_attr attr,
                                      bool user)
{
        u64 result;

        BUG_ON(!pt_level_can_have_leaf(lvl));
        BUG_ON(pa & ~X86_PT_ADDR_MASK);
        BUG_ON(!IS_ALIGNED(pa, pt_level_span(lvl)));
        BUG_ON(!(prot & MEM_PROT_READ));

        result = (u64)pa;

        result |= X86_PT_P;

        if (lvl > 0)
                result |= X86_PT_PS;

        if (prot & MEM_PROT_WRITE)
                result |= X86_PT_RW;
        if (!(prot & MEM_PROT_EXEC))
                result |= X86_PT_XD;

        if (user)
                result |= X86_PT_U;
        else
                result  |= X86_PT_G;

        switch (attr) {
        case MEM_ATTR_NORMAL:
                break;
        case MEM_ATTR_WC:
                result |= X86_PT_PWT;
                break;
        case MEM_ATTR_DEVICE:
                result |= X86_PT_PWT | X86_PT_PCD;
                break;
        }

        return (pt_entry_t){ result };
}

static inline bool pt_is_present(pt_entry_t pte)
{
        return pte.val & X86_PT_P;
}

static inline bool pt_is_leaf(pt_entry_t pte, unsigned int lvl)
{
        return lvl == 0 || (pte.val & X86_PT_PS);
}

static inline usize pt_index(vaddr va, unsigned int lvl)
{
        return (va >> pt_level_shift(lvl)) & (PTES_PER_PAGE - 1);
}

static inline usize pt_pa(pt_entry_t pte, unsigned int lvl)
{
        u64 mask = X86_PT_ADDR_MASK;

        BUG_ON(!pt_is_present(pte));

        if (pt_is_leaf(pte, lvl))
                mask &= ~pt_level_span(lvl);
        return pte.val & mask;
}

static inline enum mem_prot pt_prot(pt_entry_t pte)
{
        enum mem_prot result = MEM_PROT_READ;

        if (pte.val & X86_PT_RW)
                result |= MEM_PROT_WRITE;
        if (pte.val & X86_PT_XD)
                result |= MEM_PROT_EXEC;
        return result;
}

static inline void pt_activate(paddr root)
{
        asm volatile ("movq %0, %%cr3" :: "r"(root) : "memory");
}

#endif

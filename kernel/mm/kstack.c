#include <mm/kstack.h>

#include <arch/types.h>
#include <arch/vm_layout.h>
#include <kern/panic.h>
#include <lib/list.h>
#include <mm/frame.h>
#include <mm/pm.h>

#define GUARD_PAGES_SIZE (4 * PAGE_SIZE)
#define KSTACK_SLOT_SIZE (GUARD_PAGES_SIZE + KSTACK_SIZE)

struct free_kstack {
        LIST_NODE(struct free_kstack) list;
};

static usize kstack_mapped_slots;
static LIST_HEAD(struct free_kstack) free_stacks = LIST_INIT(&free_stacks);

static vaddr kstack_slot(usize n)
{
        return (vaddr)(KSTACK_BASE + n * KSTACK_SLOT_SIZE);
}

err_t kstack_alloc(void **out)
{
        paddr frames[KSTACK_PAGES];
        vaddr start;
        usize n = 0;
        err_t err;

        if (!LIST_IS_EMPTY(&free_stacks)) {
                struct free_kstack *stack = LIST_POP_HEAD(&free_stacks, list);

                *out = (u8 *)stack + KSTACK_SIZE;
                return ERR_OK;
        }

        start = kstack_slot(kstack_mapped_slots) + GUARD_PAGES_SIZE;
        for (; n < KSTACK_PAGES; n++) {
                TRY_GOTO(err, frame_alloc(1, &frames[n]), rollback);
                TRY_GOTO(err,
                         pm_kernel_add(start + n * PAGE_SIZE, frames[n],
                                       PAGE_SIZE,
                                       MEM_PROT_READ | MEM_PROT_WRITE,
                                       MEM_ATTR_NORMAL),
                         rollback_free);
        }

        kstack_mapped_slots++;
        *out = (void *)(uptr)(start + KSTACK_SIZE);
        return ERR_OK;

rollback_free:
        frame_free(frames[n], 1);
rollback:
        pm_kernel_remove(start, n * PAGE_SIZE);
        while (n-- > 0)
                frame_free(frames[n], 1);
        return err;
}

void kstack_free(void *top)
{
        struct free_kstack *stack = (void *)((u8 *)top - KSTACK_SIZE);

        LIST_ADD_HEAD(&free_stacks, stack, list);
}

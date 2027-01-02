#include <mm/slab.h>

#include <arch/page_size.h>
#include <arch/types.h>
#include <mm/frame.h>
#include <mm/pm.h>

err_t slab_alloc(struct slab *slab, void **out)
{
        struct free_slab *free_slab;

        BUG_ON(slab->size > PAGE_SIZE);

        free_slab = LIST_POP_HEAD(&slab->free_slabs, list);
        if (free_slab) {
                *out = free_slab;
                return ERR_OK;
        }

        if (slab->left < slab->size) {
                paddr new_frame;

                TRY(frame_alloc(1, &new_frame));
                slab->next = dmap_pa_to_va(new_frame);
                slab->left = PAGE_SIZE;
        }

        *out = slab->next;
        slab->next += slab->size;
        slab->left -= slab->size;
        return ERR_OK;
}

void slab_free(struct slab *slab, void *ptr)
{
        struct free_slab *free_slab = ptr;

        LIST_ADD_HEAD(&slab->free_slabs, free_slab, list);
}

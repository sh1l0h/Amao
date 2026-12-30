#ifndef _AMAO_PM_H_
#define _AMAO_PM_H_

#include <arch/types.h>
#include <lib/err.h>
#include <kernel/prot.h>
#include <arch/vm_layout.h>

struct pm_map {
        paddr root;
};

void pm_init();

err_t pm_map_create(struct pm_map *pm);
void pm_map_destroy(struct pm_map *pm);
void pm_map_activate(struct pm_map *pm);

err_t pm_map_lookup(struct pm_map *pm, vaddr va, paddr *pa,
                    enum mem_prot *prot);
err_t pm_map_add(struct pm_map *pm, vaddr va, paddr pa, usize size,
                 enum mem_prot prot, enum mem_attr attr);
void pm_map_remove(struct pm_map *pm, vaddr va, usize size);

err_t pm_kernel_lookup(vaddr va, paddr *pa, enum mem_prot *prot);
err_t pm_kernel_add(vaddr va, paddr pa, usize size,
                    enum mem_prot prot, enum mem_attr attr);
void pm_kernel_remove(vaddr va, usize size);

static inline void *dmap_pa_to_va(paddr pa)
{
        return (void *)(uptr)(pa + DMAP_BASE);
}

#endif

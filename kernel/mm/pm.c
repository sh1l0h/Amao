#include <mm/pm.h>

#include <arch/cpu.h>
#include <arch/pt.h>
#include <arch/vm_layout.h>
#include <boot/boot.h>
#include <kernel/init.h>
#include <mm/frame.h>
#include <mm/memmap.h>

extern char kern_text_start[];
extern char kern_text_end[];
extern char kern_rodata_start[];
extern char kern_rodata_end[];
extern char kern_data_start[];
extern char kern_data_end[];

static struct pm_map pm_kernel;

static paddr pt_offset;

static inline pt_entry_t *pt_table(paddr pa)
{
        return (pt_entry_t *)(uptr)(pa + pt_offset);
}

static err_t pm_alloc_table(paddr *out)
{
        pt_entry_t *table;

        TRY(frame_alloc(1, out));

        table = pt_table(*out);
        for (usize i = 0; i < PTES_PER_PAGE; i++)
                pt_store(&table[i], pt_empty());
        return ERR_OK;
}

static err_t pm_map_add_impl(struct pm_map *pm, vaddr va, paddr pa, usize size,
                             enum mem_prot prot, enum mem_attr attr, bool user)
{
        vaddr curr_va = va;
        paddr curr_pa = pa;
        usize curr_size = size;
        err_t err;

        BUG_ON(!IS_ALIGNED(va,   PAGE_SIZE));
        BUG_ON(!IS_ALIGNED(pa,   PAGE_SIZE));
        BUG_ON(!IS_ALIGNED(size, PAGE_SIZE));

        while (curr_size > 0) {
                pt_entry_t *table = pt_table(pm->root);

                for (unsigned int lvl = PT_LEVELS; lvl-- > 0; ) {
                        usize span = pt_level_span(lvl);
                        pt_entry_t pte =
                                pt_load(&table[pt_index(curr_va, lvl)]);

                        if (pt_is_present(pte)) {
                                BUG_ON(pt_is_leaf(pte, lvl));
                                table = pt_table(pt_pa(pte, lvl));
                                continue;
                        }

                        if (!pt_level_can_have_leaf(lvl) ||
                            !IS_ALIGNED(curr_va, span) ||
                            !IS_ALIGNED(curr_pa, span) ||
                            curr_size < span) {
                                paddr t;

                                TRY_GOTO(err, pm_alloc_table(&t), remove_added);

                                pte = pt_make_table(t, user);
                                pt_store(&table[pt_index(curr_va, lvl)], pte);
                                table = pt_table(t);
                                continue;
                        }

                        pte = pt_make_leaf(curr_pa, lvl, prot, attr, user);
                        pt_store(&table[pt_index(curr_va, lvl)], pte);

                        curr_size -= span;
                        curr_va   += span;
                        curr_pa   += span;
                        break;
                }
        }

        return ERR_OK;
remove_added:
        if (curr_size != size)
                pm_map_remove(pm, va, size - curr_size);

        return err;
}

static void pm_dmap_init()
{
        const struct memmap_range *range;

        MEMMAP_FOR_EACH(range) {
                err_t err;
                paddr start, end;

                switch (range->type) {
                case MEMMAP_USABLE:
                case MEMMAP_BOOTLOADER:
                case MEMMAP_ALLOCATED:
                        break;
                default:
                        continue;
                }
                start = ALIGN_UP(range->start, PAGE_SIZE);
                end   = ALIGN_DOWN(range->end, PAGE_SIZE);

                if (start >= end)
                        continue;

                err = pm_kernel_add((vaddr)(uptr)dmap_pa_to_va(start),
                                    start, end - start,
                                    MEM_PROT_READ | MEM_PROT_WRITE,
                                    MEM_ATTR_NORMAL);
                if (err)
                        panic("failed to make dmap for range [0x%lx-0x%lx): %s",
                              range->start, range->end, err_to_str(err));
        }
}

static void pm_image_init()
{
        paddr kern_base_pa = boot_get_kern_base_pa();
        err_t err;
        uptr tmp;

        tmp = (uptr)kern_text_start;
        err = pm_kernel_add((vaddr)tmp, kern_base_pa + ((paddr)tmp - KERN_BASE),
                            (uptr)kern_text_end - tmp,
                            MEM_PROT_READ | MEM_PROT_EXEC, MEM_ATTR_NORMAL);
        if (err)
                panic("failed to map kenrel image text section: %s",
                      err_to_str(err));

        tmp = (uptr)kern_rodata_start;
        err = pm_kernel_add((vaddr)tmp, kern_base_pa + ((paddr)tmp - KERN_BASE),
                            (uptr)kern_rodata_end - tmp, MEM_PROT_READ,
                            MEM_ATTR_NORMAL);
        if (err)
                panic("failed to map kenrel image rodata section: %s",
                      err_to_str(err));

        tmp = (uptr)kern_data_start;
        err = pm_kernel_add((vaddr)tmp, kern_base_pa + ((paddr)tmp - KERN_BASE),
                            (uptr)kern_data_end - tmp,
                            MEM_PROT_READ | MEM_PROT_WRITE, MEM_ATTR_NORMAL);
        if (err)
                panic("failed to map kenrel image data section: %s",
                      err_to_str(err));
}

static void pm_kernel_prealloc_top()
{
        pt_entry_t *table = pt_table(pm_kernel.root);
        usize span = pt_level_span(PT_LEVELS - 1);

        for (vaddr va = KSTACK_BASE; va < KSTACK_END; va += span) {
                pt_entry_t *slot = &table[pt_index(va, PT_LEVELS - 1)];
                pt_entry_t pte = pt_load(slot);
                err_t err;
                paddr new_table;

                if (pt_is_present(pte))
                        continue;

                err = pm_alloc_table(&new_table);
                if (err)
                        panic("failed to preallocate top level tables in kernel: %s",
                              err_to_str(err));

                pt_store(slot, pt_make_table(new_table, false));
        }
}

static void pm_kernel_init()
{
        paddr root;
        err_t err;

        err = pm_alloc_table(&root);
        if (err)
                panic("failed to allocate top table for kernel: %s",
                      err_to_str(err));

        pm_kernel.root = root;
        pm_dmap_init();
        pm_image_init();
        pm_kernel_prealloc_top();
}

void pm_init()
{
        pt_offset = (paddr)(uptr)boot_pa_to_va(0);

        pm_kernel_init();

        arch_init_mem_attr();
        pm_map_activate(&pm_kernel);

        pt_offset = DMAP_BASE;
}

err_t pm_map_create(struct pm_map *pm)
{
        BUG_ON(!pm);

        return pm_alloc_table(&pm->root);
}

void pm_map_destroy(struct pm_map *pm)
{
        (void)pm;
}

void pm_map_activate(struct pm_map *pm)
{
        pt_activate(pm->root);
}

err_t pm_map_lookup(struct pm_map *pm, vaddr va, paddr *pa,
                    enum mem_prot *prot)
{
        pt_entry_t *table = pt_table(pm->root);

        for (unsigned int lvl = PT_LEVELS; lvl-- > 0; ) {
                pt_entry_t pte = pt_load(&table[pt_index(va, lvl)]);

                if (!pt_is_present(pte))
                        return ERR_NOTFOUND;

                if (!pt_is_leaf(pte, lvl)) {
                        table = pt_table(pt_pa(pte, lvl));
                        continue;
                }

                *prot = pt_prot(pte);
                *pa   = pt_pa(pte, lvl);
                return ERR_OK;
        }

        panic("no leaf after level 0, va %lx", va);
        return ERR_NOTFOUND;
}

err_t pm_map_add(struct pm_map *pm, vaddr va, paddr pa, usize size,
                 enum mem_prot prot, enum mem_attr attr)
{
        return pm_map_add_impl(pm, va, pa, size, prot, attr, true);
}

void pm_map_remove(struct pm_map *pm, vaddr va, usize size)
{
        BUG_ON(!IS_ALIGNED(va,   PAGE_SIZE));
        BUG_ON(!IS_ALIGNED(size, PAGE_SIZE));

        while (size > 0) {
                pt_entry_t *table = pt_table(pm->root);

                for (unsigned int lvl = PT_LEVELS; lvl-- > 0; ) {
                        usize index = pt_index(va, lvl);
                        pt_entry_t pte = pt_load(&table[index]);
                        usize span = pt_level_span(lvl);

                        if (!pt_is_present(pte)) {
                                usize skip = span - (va & (span - 1));

                                size = skip > size ? 0 : size - skip;
                                va  += skip;
                                break;
                        }

                        if (!pt_is_leaf(pte, lvl)) {
                                table = pt_table(pt_pa(pte, lvl));
                                continue;
                        }

                        BUG_ON(!IS_ALIGNED(va, span));
                        BUG_ON(span > size);

                        pt_store(&table[index], pt_empty());

                        tlb_flush_page(va);

                        size -= span;
                        va   += span;
                        break;
                }
        }
}

err_t pm_kernel_lookup(vaddr va, paddr *pa, enum mem_prot *prot)
{
        return pm_map_lookup(&pm_kernel, va, pa, prot);
}

err_t pm_kernel_add(vaddr va, paddr pa, usize size,
                    enum mem_prot prot, enum mem_attr attr)
{
        return pm_map_add_impl(&pm_kernel, va, pa, size, prot, attr, false);
}

void pm_kernel_remove(vaddr va, usize size)
{
        pm_map_remove(&pm_kernel, va, size);
}

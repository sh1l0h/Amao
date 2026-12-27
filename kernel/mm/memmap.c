#include <mm/memmap.h>

#include <arch/page_size.h>
#include <kern/log.h>
#include <kern/panic.h>
#include <lib/align.h>
#include <lib/minmax.h>
#include <lib/string.h>
#include <stdckdint.h>

struct memmap memmap;

static void memmap_insert(usize i, paddr start, paddr end,
                             enum memmap_range_type type)
{
        if (memmap.count >= MEMMAP_MAX)
            panic("MEMMAP_MAX hit, increase it!");

        if (i < memmap.count)
                memmove(&memmap.ranges[i + 1], &memmap.ranges[i],
                        (memmap.count - i) * sizeof(*memmap.ranges));

        memmap.ranges[i].start = start;
        memmap.ranges[i].end   = end;
        memmap.ranges[i].type  = type;
        memmap.count++;
}

static void memmap_split(usize i, paddr addr)
{
        struct memmap_range *range = &memmap.ranges[i];

        memmap_insert(i + 1, addr, range->end, range->type);
        range->end = addr;
}

static void memmap_set_without_merging(paddr start, paddr end,
                                       enum memmap_range_type type)
{
        usize i = 0;

        while (i < memmap.count && memmap.ranges[i].end <= start)
                i++;

        if (i < memmap.count && memmap.ranges[i].start < start) {
                memmap_split(i, start);
                i++;
        }

        for (paddr pos = start; pos < end; i++) {
                struct memmap_range *curr = &memmap.ranges[i];

                if (i == memmap.count || end <= curr->start) {
                        memmap_insert(i, pos, end, type);
                        break;
                }

                if (pos < curr->start) {
                        memmap_insert(i, pos, curr->start, type);
                        i++;
                        curr = &memmap.ranges[i];
                }

                if (end < curr->end)
                        memmap_split(i, end);
                curr->type = MAX(type, curr->type);
                pos = curr->end;
        }
}

static void memmap_merge()
{
        usize out = 0;

        if (memmap.count == 0)
                return;

        for (usize i = 1; i < memmap.count; i++) {
                struct memmap_range *prev = &memmap.ranges[out];
                struct memmap_range *curr = &memmap.ranges[i];

                if (prev->end == curr->start && prev->type == curr->type)
                        prev->end = curr->end;
                else
                        memmap.ranges[++out] = *curr;
        }
        memmap.count = out + 1;
}

void memmap_set(paddr start, paddr end, enum memmap_range_type type)
{
        memmap_set_without_merging(start, end, type);
        memmap_merge();
}

err_t memmap_steal_frames(usize n , paddr *out)
{
        paddr bytes;

        if (!out || ckd_mul(&bytes, n, PAGE_SIZE))
                return ERR_INVAL;

        for (usize i = 0; i < memmap.count; i++) {
                struct memmap_range *range = &memmap.ranges[i];
                paddr start;
                paddr end;

                if (range->type != MEMMAP_USABLE)
                        continue;

                start = ALIGN_UP(range->start, PAGE_SIZE);
                end = start + bytes;
                if (end > range->end)
                        continue;

                memmap_set(start, end, MEMMAP_ALLOCATED);

                *out = start;
                return ERR_OK;
        }

        return ERR_NOMEM;
}

err_t memmap_usable_end(paddr *out)
{
        for (usize i = 0; i < memmap.count; i++) {
                struct memmap_range *range =
                        &memmap.ranges[memmap.count - 1 - i];

                if (range->type == MEMMAP_USABLE ||
                    range->type == MEMMAP_BOOTLOADER) {
                        *out = range->end;
                        return ERR_OK;
                }
        }

        return ERR_NOTFOUND;
}

void memmap_print()
{
        for (usize i = 0; i < memmap.count; i++) {
                struct memmap_range *range = &memmap.ranges[i];
                paddr size = range->end - range->start;
                const char *str = memmap_range_type_str(range->type);

                log_info("[0x%016lx-0x%016lx) %lu KiB %s", range->start,
                         range->end, size >> 10, str);
        }
}

const char *memmap_range_type_str(enum memmap_range_type type)
{
        switch (type) {
        case MEMMAP_USABLE:
                return "Usable";
        case MEMMAP_BOOTLOADER:
                return "Bootloader reclaimable";
        case MEMMAP_ACPI_RECLAIM:
                return "ACPI reclaimable";
        case MEMMAP_RESERVED:
                return "Reserved";
        case MEMMAP_ALLOCATED:
                return "Allocated";
        }
        return "Unkown";
}


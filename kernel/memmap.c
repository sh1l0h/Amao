#include <kernel/memmap.h>

#include <kernel/log.h>
#include <kernel/minmax.h>
#include <kernel/panic.h>
#include <kernel/string.h>

static struct memmap memmap_data;
const struct memmap *memmap;

static void memmap_insert(usize i, paddr start, paddr end,
                             enum memmap_range_type type)
{
        if (memmap_data.count >= MEMMAP_MAX)
            panic("MEMMAP_MAX hit, increase it!");

        if (i < memmap_data.count)
                memmove(&memmap_data.ranges[i + 1], &memmap_data.ranges[i],
                        (memmap_data.count - i) * sizeof(*memmap_data.ranges));

        memmap_data.ranges[i].start = start;
        memmap_data.ranges[i].end   = end;
        memmap_data.ranges[i].type  = type;
        memmap_data.count++;
}

static void memmap_split(usize i, paddr addr)
{
        struct memmap_range *range = &memmap_data.ranges[i];

        memmap_insert(i + 1, addr, range->end, range->type);
        range->end = addr;
}

static void memmap_set_without_merging(paddr start, paddr end,
                                       enum memmap_range_type type)
{
        usize i = 0;

        while (i < memmap_data.count && memmap_data.ranges[i].end <= start)
                i++;

        if (i < memmap_data.count && memmap_data.ranges[i].start < start) {
                memmap_split(i, start);
                i++;
        }

        for (paddr pos = start; pos < end; i++) {
                struct memmap_range *curr = &memmap_data.ranges[i];

                if (i == memmap_data.count || end <= curr->start) {
                        memmap_insert(i, pos, end, type);
                        break;
                }

                if (pos < curr->start) {
                        memmap_insert(i, pos, curr->start, type);
                        i++;
                        curr = &memmap_data.ranges[i];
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

        if (memmap_data.count == 0)
                return;

        for (usize i = 1; i < memmap_data.count; i++) {
                struct memmap_range *prev = &memmap_data.ranges[out];
                struct memmap_range *curr = &memmap_data.ranges[i];

                if (prev->end == curr->start && prev->type == curr->type)
                        prev->end = curr->end;
                else
                        memmap_data.ranges[++out] = *curr;
        }
        memmap_data.count = out + 1;
}

void memmap_set(paddr start, paddr end, enum memmap_range_type type)
{
        BUG_ON(memmap);
        memmap_set_without_merging(start, end, type);
        memmap_merge();
}

void memmap_seal()
{
        BUG_ON(memmap);
        memmap = &memmap_data;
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
        }
        return "Unkown";
}

void memmap_print()
{
        MEMMAP_FOR_EACH(range) {
                paddr size = range->end - range->start;
                const char *str = memmap_range_type_str(range->type);

                log_info("[0x%016lx-0x%016lx) %lu KiB %s", range->start,
                         range->end, size >> 10, str);
        }
}

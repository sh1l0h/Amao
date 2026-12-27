#ifndef _AMAO_MEMMAP_H_
#define _AMAO_MEMMAP_H_

#include <arch/types.h>
#include <lib/err.h>

#define MEMMAP_MAX 64

enum memmap_range_type : u32{
        MEMMAP_USABLE = 0,
        MEMMAP_BOOTLOADER,
        MEMMAP_ACPI_RECLAIM,
        MEMMAP_RESERVED,
        MEMMAP_ALLOCATED,
};

/* Stores ranges from start to end not including, so [start, end) */
struct memmap_range {
        paddr start, end;
        enum memmap_range_type type;
};

struct memmap {
        struct memmap_range ranges[MEMMAP_MAX];
        usize count;
};

extern struct memmap memmap;

void  memmap_set(paddr start, paddr end, enum memmap_range_type type);
err_t memmap_steal_frames(usize n , paddr *out);
err_t memmap_usable_end(paddr *out);
void  memmap_print();

const char *memmap_range_type_str(enum memmap_range_type type);

#define MEMMAP_FOR_EACH(r) \
        for (r = memmap.ranges; r < memmap.ranges + memmap.count; r++)

#endif

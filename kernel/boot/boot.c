#include <kernel/types.h>

#include "limine.h"

USED SECTION(".limine_requests")
static volatile u64 base_revision[] = LIMINE_BASE_REVISION(6);

USED SECTION(".limine_requests")
static volatile struct limine_memmap_request memmap_request = {
        .id = LIMINE_MEMMAP_REQUEST,
        .revision = 0,
};

USED SECTION(".limine_requests_start")
static volatile u64 requests_start[] = LIMINE_REQUESTS_START_MARKER;

USED SECTION(".limine_requests_end")
static volatile u64 requests_end[] = LIMINE_REQUESTS_END_MARKER;

void boot_memmap_init()
{
        struct 
}

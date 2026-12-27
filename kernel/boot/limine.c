#include <boot/boot.h>

#include <arch/types.h>
#include <arch/page_size.h>
#include <kern/log.h>
#include <kern/panic.h>
#include <lib/align.h>
#include <mm/memmap.h>

#include "limine.h"

USED SECTION(".limine_requests")
static volatile u64 base_revision[] = LIMINE_BASE_REVISION(6);

USED SECTION(".limine_requests")
static volatile struct limine_memmap_request memmap_request = {
        .id = LIMINE_MEMMAP_REQUEST_ID,
        .revision = 0,
};

USED SECTION(".limine_requests")
static volatile struct limine_hhdm_request hhdm_request = {
        .id = LIMINE_HHDM_REQUEST_ID,
        .revision = 0,
};

USED SECTION(".limine_requests")
static volatile struct limine_executable_address_request address_request = {
        .id = LIMINE_EXECUTABLE_ADDRESS_REQUEST_ID,
        .revision = 0,
};

USED SECTION(".limine_requests_start")
static volatile u64 requests_start[] = LIMINE_REQUESTS_START_MARKER;

USED SECTION(".limine_requests_end")
static volatile u64 requests_end[] = LIMINE_REQUESTS_END_MARKER;

extern char kern_start[];
extern char kern_end[];

static enum memmap_range_type limine_memmap_type(u64 type)
{
        switch (type) {
        case LIMINE_MEMMAP_USABLE:
                return MEMMAP_USABLE;
        case LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE:
                return MEMMAP_BOOTLOADER;
        case LIMINE_MEMMAP_ACPI_RECLAIMABLE:
                return MEMMAP_ACPI_RECLAIM;
        case LIMINE_MEMMAP_RESERVED:
        case LIMINE_MEMMAP_ACPI_NVS:
        case LIMINE_MEMMAP_BAD_MEMORY:
        case LIMINE_MEMMAP_EXECUTABLE_AND_MODULES:
        case LIMINE_MEMMAP_FRAMEBUFFER:
        case LIMINE_MEMMAP_RESERVED_MAPPED:
                return MEMMAP_RESERVED;
        default:
                log_warn("unknown limine memmap type %lu, treating as reserved",
                         type);
                return MEMMAP_RESERVED;
        }
}

void boot_memmap_init()
{
        const struct limine_memmap_response *response = memmap_request.response;

        if (!response)
                panic("no memory map from the bootloader");

        for (u64 i = 0; i < response->entry_count; i++) {
                struct limine_memmap_entry *entry = response->entries[i];

                memmap_set(entry->base, entry->base + entry->length,
                           limine_memmap_type(entry->type));
        }

        memmap_set(ALIGN_DOWN(boot_get_kern_base_pa(), PAGE_SIZE),
                   ALIGN_UP(boot_get_kern_end_pa(), PAGE_SIZE),
                   MEMMAP_ALLOCATED);
}

void *boot_pa_to_va(paddr pa)
{
        const struct limine_hhdm_response *response = hhdm_request.response;

        return (void *)(uptr)(pa + response->offset);
}

paddr boot_get_kern_base_pa()
{
        const struct limine_executable_address_response *response =
                address_request.response;

        return (paddr)response->physical_base;
}

paddr boot_get_kern_end_pa()
{
        return boot_get_kern_base_pa() + (kern_end - kern_start);
}

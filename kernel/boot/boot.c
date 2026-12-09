#include <kernel/types.h>

#include "limine.h"

#define REQ __attribute__((used, section(".limine_requests")))

REQ static volatile u64 base_revision[] = LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests_start")))
static volatile u64 requests_start[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile u64 requests_end[] = LIMINE_REQUESTS_END_MARKER;

#include "trap.h"

#include <kern/log.h>

void trap_double_fault(struct trap_frame *frame)
{
        log_info("double fault");
}

void trap_page_fault(struct trap_frame *frame)
{
        log_info("page fault");
        *(volatile char *)0x0;
}

void trap_unexpected(struct trap_frame *frame)
{
        log_info("unexpected fault");
}

void trap_unexpected_with_error(struct trap_frame *frame)
{
        log_info("unexpected error fault");
}

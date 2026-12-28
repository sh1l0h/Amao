#include "trap.h"

#include <kern/log.h>
#include <kern/panic.h>

static bool trap_is_from_user(struct trap_frame *frame)
{
        return (frame->cs & 3) != 0;
}

static void trap_dump(struct trap_frame *frame)
{
        log_err("RIP 0x%016lx RSP 0x%016lx SS  0x%016lx",
                frame->rip, frame->rsp, frame->ss);
        log_err("RFL 0x%016lx CS  0x%016lx (%s)",
                frame->rflags, frame->cs,
                trap_is_from_user(frame) ? "USER" : "KERNEL");
        log_err("RAX 0x%016lx RBX 0x%016lx RCX 0x%016lx",
                frame->rax, frame->rbx, frame->rcx);
        log_err("RDX 0x%016lx RSI 0x%016lx RDI 0x%016lx",
                frame->rdx, frame->rsi, frame->rdi);
        log_err("RBP 0x%016lx R8  0x%016lx R9  0x%016lx",
                frame->rbp, frame->r8, frame->r9);
        log_err("R10 0x%016lx R11 0x%016lx R12 0x%016lx",
                frame->r10, frame->r11, frame->r12);
        log_err("R13 0x%016lx R14 0x%016lx R15 0x%016lx",
                frame->r13, frame->r14, frame->r15);
}

[[noreturn]]
static void trap_panic(struct trap_frame *frame, char *what)
{
        log_err("%s (vector %lu, error %lu)", what, frame->vector,
                frame->err);
        trap_dump(frame);
        panic_without_msg();
}

void trap_double_fault(struct trap_frame *frame)
{
        trap_panic(frame, "double fault");
}

void trap_page_fault(struct trap_frame *frame)
{
        trap_panic(frame, "page fault");
}

void trap_unexpected(struct trap_frame *frame)
{
        trap_panic(frame, "unexpected fault");
}

void trap_unexpected_with_error(struct trap_frame *frame)
{
        trap_panic(frame, "unexpected fault");
}

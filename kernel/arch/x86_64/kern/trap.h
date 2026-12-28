#ifndef _AMAO_ARCH_TRAP_H_
#define _AMAO_ARCH_TRAP_H_

#define TRAP_DIVIDE_ERROR                  0
#define TRAP_DEBUG                         1
#define TRAP_NONMASKABLE_INTERRUPT         2
#define TRAP_BREAKPOINT                    3
#define TRAP_OVERFLOW                      4
#define TRAP_BOUND_RANGE                   5
#define TRAP_INVALID_OPCODE                6
#define TRAP_DEVICE_NOT_AVAILABLE          7
#define TRAP_DOUBLE_FAULT                  8
#define TRAP_COPROCESSOR_SEGMENT_OVERRUN   9
#define TRAP_INVALID_TSS                   10
#define TRAP_SEGMENT_NOT_PRESENT           11
#define TRAP_STACK_SEGMENT_FAULT           12
#define TRAP_GENERAL_PROTECTION            13
#define TRAP_PAGE_FAULT                    14
#define TRAP_FLOATING_POINT_ERROR          16
#define TRAP_ALIGNMENT_CHECK               17
#define TRAP_MACHINE_CHECK                 18
#define TRAP_SIMD_FLOATING_POINT_EXCEPTION 19
#define TRAP_VIRTUALIZATION_EXCEPTION      20
#define TRAP_CONTROL_PROTECTION            21

#define TRAP_UNKNOWN 256
#define IDT_ENTRIES  256

#ifndef __ASSEMBLER__

#include <lib/types.h>

struct trap_frame {
        u64 rax, rbx, rcx, rdx, rsi, rdi, rbp;
        u64 r8, r9, r10, r11, r12, r13, r14, r15;
        u64 vector;
        u64 err;
        u64 rip, cs, rflags, rsp, ss;
};

void trap_double_fault(struct trap_frame *frame);
void trap_page_fault(struct trap_frame *frame);
void trap_unexpected(struct trap_frame *frame);
void trap_unexpected_with_error(struct trap_frame *frame);

#endif

#endif

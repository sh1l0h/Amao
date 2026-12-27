#include "trap.h"

.macro PUSH_REGISTERS
        pushq %r15
        pushq %r14
        pushq %r13
        pushq %r12
        pushq %r11
        pushq %r10
        pushq %r9
        pushq %r8
        pushq %rbp
        pushq %rdi
        pushq %rsi
        pushq %rdx
        pushq %rcx
        pushq %rbx
        pushq %rax
.endm

.macro POP_REGISTERS
        popq %rax
        popq %rbx
        popq %rcx
        popq %rdx
        popq %rsi
        popq %rdi
        popq %rbp
        popq %r8
        popq %r9
        popq %r10
        popq %r11
        popq %r12
        popq %r13
        popq %r14
        popq %r15
.endm

.macro EXCEPTION name, handler, vector, error
.globl \name
\name:
.if \error == 0
        pushq $0
.endif
        pushq $\vector
        testb $3, 24(%rsp)
        jz 1f
        swapgs
1:
        PUSH_REGISTERS

        cld
        mov %rsp, %rdi
        call \handler

        POP_REGISTERS
        testb $3, 24(%rsp)
        jz 2f
        swapgs
2:
        addq $16, %rsp
        iretq
.endm

.text
        EXCEPTION entry_double_fault, trap_double_fault, TRAP_DOUBLE_FAULT, 1
        EXCEPTION entry_page_fault, trap_page_fault, TRAP_PAGE_FAULT, 1
        EXCEPTION entry_unexpected, trap_unexpected, TRAP_UNKNOWN, 0
        EXCEPTION entry_unexpected_with_error, trap_unexpected_with_error, \
                TRAP_UNKNOWN, 1

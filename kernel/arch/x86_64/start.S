#define BOOT_STACK_SIZE 16384

.bss
.balign 16
boot_stack:
        .skip BOOT_STACK_SIZE
boot_stack_top:

.text
.global start
start:
        leaq boot_stack_top(%rip), %rsp
        xorl %ebp, %ebp
        call kmain
1:
        cli
        hlt
        jmp 1b

#include <kernel/init.h>

#include "gdt.h"
#include "idt.h"

void arch_early_init()
{
        gdt_init();
        idt_init();
}

#include "idt.h"

#include <arch/page_size.h>
#include <lib/bits.h>
#include <lib/cdefs.h>
#include <lib/types.h>

#include "gdt.h"
#include "trap.h"

#define GATE_PRESENT          BIT(7)
#define GATE_PRIVILEGE(level) ((level) << 5)
#define GATE_TYPE_INTERRUPT   0xE

#define GATE_INTERRUPT (GATE_PRESENT | GATE_PRIVILEGE(0) | GATE_TYPE_INTERRUPT)

struct PACKED idt_ptr {
        u16 size;
        u64 offset;
};

struct PACKED idt_gate {
        u16 offset_low;
        u16 selector;
        u8  ist;
        u8  type_attr;
        u16 offset_mid;
        u32 offset_high;
        u32 zero;
};

static alignas(PAGE_SIZE) struct idt_gate idt[IDT_ENTRIES];
static_assert(sizeof(idt) == PAGE_SIZE);

void entry_double_fault();
void entry_page_fault();
void entry_unexpected();
void entry_unexpected_with_error();

static void idt_set_gate(usize vector, u64 handler, u8 attr, u8 ist)
{
        struct idt_gate *gate = &idt[vector];

        gate->offset_low  = handler & 0xFFFF;
        gate->selector    = SEG_SEL_KERN_CODE;
        gate->ist         = ist;
        gate->type_attr        = attr;
        gate->offset_mid  = (handler >> 16) & 0xFFFF;
        gate->offset_high = handler >> 32;
        gate->zero        = 0;
}

void idt_init()
{
        struct idt_ptr idtr = {
                .size   = sizeof(idt) - 1,
                .offset = (u64)(uptr)idt,
        };

        for (usize i = 0; i < IDT_ENTRIES; i++)
                idt_set_gate(i, (u64)(uptr)entry_unexpected, GATE_INTERRUPT, 0);

        idt_set_gate(TRAP_INVALID_TSS, (u64)(uptr)entry_unexpected_with_error,
                     GATE_INTERRUPT, 0);
        idt_set_gate(TRAP_SEGMENT_NOT_PRESENT,
                     (u64)(uptr)entry_unexpected_with_error, GATE_INTERRUPT, 0);
        idt_set_gate(TRAP_STACK_SEGMENT_FAULT,
                     (u64)(uptr)entry_unexpected_with_error, GATE_INTERRUPT, 0);
        idt_set_gate(TRAP_GENERAL_PROTECTION,
                     (u64)(uptr)entry_unexpected_with_error, GATE_INTERRUPT, 0);
        idt_set_gate(TRAP_ALIGNMENT_CHECK,
                     (u64)(uptr)entry_unexpected_with_error, GATE_INTERRUPT, 0);
        idt_set_gate(TRAP_CONTROL_PROTECTION,
                     (u64)(uptr)entry_unexpected_with_error, GATE_INTERRUPT, 0);

        idt_set_gate(TRAP_DOUBLE_FAULT, (u64)(uptr)entry_double_fault,
                     GATE_INTERRUPT, 0);
        idt_set_gate(TRAP_PAGE_FAULT, (u64)(uptr)entry_page_fault,
                     GATE_INTERRUPT, 0);

        asm volatile ("lidt %0" :: "m"(idtr) : "memory");
}

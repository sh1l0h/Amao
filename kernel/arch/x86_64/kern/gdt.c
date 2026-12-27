#include "gdt.h"

#include <lib/bits.h>
#include <lib/cdefs.h>
#include <lib/types.h>

#define SEG_DESC_ACCESSED      BIT(0)
#define SEG_DESC_CODE_READABLE BIT(1)
#define SEG_DESC_DATA_WRITABLE BIT(1)
#define SEG_DESC_EXECUTABLE    BIT(3)
#define SEG_DESC_S             BIT(4)
#define SEG_DESC_DPL(dpl)      ((dpl) << 5)
#define SEG_DESC_USER          (SEG_DESC_DPL(3))
#define SEG_DESC_PRESENT       BIT(7)

#define SEG_DESC_LONG_CODE BIT(1)
#define SEG_DESC_DB        BIT(2)
#define SEG_DESC_G         BIT(3)

#define SEG_DESC_ACC_CODE (SEG_DESC_ACCESSED | SEG_DESC_CODE_READABLE | \
                           SEG_DESC_EXECUTABLE | SEG_DESC_S | SEG_DESC_PRESENT)
#define SEG_DESC_ACC_DATA (SEG_DESC_ACCESSED | SEG_DESC_DATA_WRITABLE | \
                           SEG_DESC_S | SEG_DESC_PRESENT)

#define SEG_DESC_FLAGS_DATA (SEG_DESC_DB | SEG_DESC_G)
#define SEG_DESC_FLAGS_CODE (SEG_DESC_LONG_CODE | SEG_DESC_G)

#define GDT_ENTRY(base, limit, access, flags) \
        (((limit)  & 0xFFFFlu) |              \
         (((base)  & 0xFFFFFFlu) << 16) |     \
         ((access) << 40) |                   \
         (((limit) & 0xF0000lu) << 32) |      \
         ((flags) << 52) |                    \
         (((base)  & 0xFF000000lu) << 32))

struct PACKED gdt_ptr {
        u16 limit;
        u64 base;
};

static alignas(16) u64 gdt[] = {
        [GDT_NULL] = 0x0,
        [GDT_KERN_CODE] = GDT_ENTRY(0x0, 0xFFFFF, SEG_DESC_ACC_CODE,
                                    SEG_DESC_FLAGS_CODE),
        [GDT_KERN_DATA] = GDT_ENTRY(0x0, 0xFFFFF, SEG_DESC_ACC_DATA,
                                    SEG_DESC_FLAGS_DATA),
        [GDT_USER_CODE] = GDT_ENTRY(0x0, 0xFFFFF, SEG_DESC_ACC_CODE |
                                    SEG_DESC_USER, SEG_DESC_FLAGS_CODE),
        [GDT_USER_DATA] = GDT_ENTRY(0x0, 0xFFFFF, SEG_DESC_ACC_DATA |
                                    SEG_DESC_USER, SEG_DESC_FLAGS_DATA),
};


void gdt_init()
{
        struct gdt_ptr gdtr = {
                .limit = sizeof(gdt) - 1,
                .base = (u64)&gdt,
        };

        asm volatile ("lgdt %0\n"
                      "xor %%ax, %%ax\n"
                      "mov %%ax, %%ss\n"
                      "mov %%ax, %%ds\n"
                      "mov %%ax, %%es\n"
                      "mov %%ax, %%fs\n"
                      "mov %%ax, %%gs\n"
                      "pushq %1\n"
                      "lea 1f(%%rip), %%rax\n"
                      "pushq %%rax\n"
                      "lretq\n"
                      "1:"
                      :
                      : "m"(gdtr), "i"(SEG_SEL_KERN_CODE)
                      : "rax", "memory");
}

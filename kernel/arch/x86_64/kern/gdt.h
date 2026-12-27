#ifndef _AMAO_ARCH_GDT_H_
#define _AMAO_ARCH_GDT_H_

#define GDT_NULL          0
#define GDT_KERN_CODE     1
#define GDT_KERN_DATA     2
#define GDT_USER_CODE     3
#define GDT_USER_DATA     4
#define GDT_TSS           5

#define SEG_DESC_SHIFT 3
#define SEG_DESC_SIZE  BIT(SEG_DESC_SHIFT)

#define SEG_SEL_KERN_CODE (GDT_KERN_CODE << SEG_DESC_SHIFT)
#define SEG_SEL_KERN_DATA (GDT_KERN_DATA << SEG_DESC_SHIFT)
#define SEG_SEL_USER_CODE (GDT_USER_CODE << SEG_DESC_SHIFT)
#define SEG_SEL_USER_DATA (GDT_USER_DATA << SEG_DESC_SHIFT)

void gdt_init();

#endif

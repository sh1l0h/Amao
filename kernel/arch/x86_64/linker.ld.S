#include <arch/page_size.h>
#include <arch/vm_layout.h>

OUTPUT_FORMAT(elf64-x86-64)

ENTRY(start)

PHDRS
{
        limine_requests PT_LOAD;
        text            PT_LOAD;
        rodata          PT_LOAD;
        data            PT_LOAD;
}

SECTIONS
{
        . = KERN_BASE;

        kern_start = .;

        .limine_requests : {
                KEEP(*(.limine_requests_start))
                KEEP(*(.limine_requests))
                KEEP(*(.limine_requests_end))
        } :limine_requests

        . = ALIGN(PAGE_SIZE);

        .text : {
                kern_text_start = .;
                *(.text .text.*)
                . = ALIGN(PAGE_SIZE);
                kern_text_end = .;
        } :text

        .rodata : {
                kern_rodata_start = .;
                *(.rodata .rodata.*)
                . = ALIGN(PAGE_SIZE);
                kern_rodata_end = .;
        } :rodata

        .data : {
                kern_data_start = .;
                *(.data .data.*)
        } :data

        .bss : {
                *(.bss .bss.*)
                *(COMMON)
                . = ALIGN(PAGE_SIZE);
                kern_data_end = .;
        } :data

        kern_end = .;

        /DISCARD/ : {
                *(.note.gnu.build-id)
                *(.eh_frame*)
                *(.note .note.*)
        }
}

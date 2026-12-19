ARCH_CFLAGS  := --target=x86_64-unknown-none-elf -mcmodel=kernel \
		-mno-red-zone -mgeneral-regs-only
ARCH_LDFLAGS := -m elf_x86_64

LIMINE_EFI := BOOTX64.EFI
LIMINE_FILES := limine-bios.sys limine-bios-cd.bin limine-uefi-cd.bin

XORRISO_FLAGS := -R -r -J -b boot/limine/limine-bios-cd.bin -no-emul-boot \
		 -boot-load-size 4 -boot-info-table -hfsplus -apm-block-size \
		 2048 --efi-boot boot/limine/limine-uefi-cd.bin -efi-boot-part \
		 --efi-boot-image --protective-msdos-label

QEMU := qemu-system-x86_64
QEMU_FLAGS := -M q35 -m 512M -smp 1

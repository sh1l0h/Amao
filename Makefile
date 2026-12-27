.SUFFIXES:
.DELETE_ON_ERROR:

OS_NAME    := amao
OS_VERSION := 0.0.1
ARCH       ?= x86_64

CC := clang
LD := ld.lld

ARCH_DIR := kernel/arch/$(ARCH)
BUILD    := build/$(ARCH)
KERN     := $(BUILD)/$(OS_NAME).elf
LDSCRIPT := $(BUILD)/linker.ld
ISO_ROOT := $(BUILD)/iso_root
ISO      := $(BUILD)/$(OS_NAME).iso
QEMU_LOG := $(BUILD)/qemu.log

include $(ARCH_DIR)/config.mk

DEPS           := deps
LIMINE_VERSION := 12.11.3
LIMINE_URL     := https://github.com/Limine-Bootloader/Limine/releases/download/v$(LIMINE_VERSION)/limine-binary.tar.xz
LIMINE_SHA256  := db529e27919dfac716e59992fedc7930271debc86eb584461ebea59c6ad07b7b
LIMINE_DIR     := $(DEPS)/limine-$(LIMINE_VERSION)
LIMINE_TOOL    := $(LIMINE_DIR)/limine
LIMINE_CONF    := iso/limine.conf

ifeq ($(V), 1)
	Q :=
	SUBMAKE_Q :=
	msg = @true
	quiet_run = $(1)
else
	Q := @
	SUBMAKE_Q := -s --no-print-directory
	msg = @printf '  %-8s %s\n' $(1) $(2)
	quiet_run = out=$$($(1) 2>&1) || { printf '%s\n' "$$out" >&2; exit 1; }
endif

CPPFLAGS := -Ilib/include \
	    -Ikernel/include \
	    -I$(ARCH_DIR)/include \
	    -MMD -MP

CFLAGS   := -std=gnu23 -O2 -g \
	    -Wall -Wextra \
	    -ffreestanding \
	    -fno-stack-protector \
	    -fno-pic -fno-pie \
	    -fno-asynchronous-unwind-tables \
	    $(ARCH_CFLAGS)

ASFLAGS  :=

LDFLAGS  := -T $(LDSCRIPT) \
	    $(ARCH_LDFLAGS)

QEMU_COMMON := $(QEMU_FLAGS) -cdrom $(ISO) -serial stdio -no-reboot -no-shutdown

COMPONENTS := lib $(ARCH_DIR) kernel/kern kernel/boot kernel/mm

SRCS :=

define component
src :=
dep :=
include $(1)/sources.mk
SRCS += $$(addprefix $(1)/,$$(src))
$$(BUILD)/$(1)/%: CPPFLAGS := $(CPPFLAGS) -I$(1)/include \
	$$(addprefix -I,$$(wildcard $(1)/common)) \
	$$(foreach d,$$(dep),-I$$(d)/include)
endef

$(foreach c,$(COMPONENTS),$(eval $(call component,$(c))))

OBJS := $(addprefix $(BUILD)/, $(addsuffix .o,$(SRCS)))

.PHONY: all run run-log iso kernel clean distclean

all: iso

iso: $(ISO)

kernel: $(KERN)

$(BUILD)/%.c.o: %.c
	@mkdir -p $(@D)
	$(call msg,CC,$<)
	$(Q)$(CC) $(CPPFLAGS) $(CFLAGS) \
		-DLOG_PREFIX_DEFAULT=\"$(basename $(notdir $<))\" -c $< -o $@

$(BUILD)/%.S.o: %.S
	@mkdir -p $(@D)
	$(call msg,ASM,$<)
	$(Q)$(CC) $(CPPFLAGS) $(ASFLAGS) -c $< -o $@

$(LDSCRIPT): $(ARCH_DIR)/linker.ld.S
	@mkdir -p $(@D)
	$(call msg,GEN,$@)
	$(Q)$(CC) $(CPPFLAGS) -E -P -x c -D__ASSEMBLER__ -MT $@ $< -o $@

$(KERN): $(OBJS) $(LDSCRIPT)
	$(call msg,LD,$@)
	$(Q)$(LD) $(LDFLAGS) $(OBJS) -o $@

$(LIMINE_TOOL):
	$(call msg,FETCH,"limine $(LIMINE_VERSION)")
	$(Q)rm -rf $(LIMINE_DIR)
	$(Q)mkdir -p $(LIMINE_DIR)
	$(Q)curl -fsSL $(LIMINE_URL) -o $(LIMINE_DIR).tar.xz
	$(Q)echo "$(LIMINE_SHA256) $(LIMINE_DIR).tar.xz" | sha256sum -c --quiet
	$(Q)tar -xJf $(LIMINE_DIR).tar.xz -C $(LIMINE_DIR) --strip-components=1
	$(Q)rm $(LIMINE_DIR).tar.xz
	$(Q)$(MAKE) $(SUBMAKE_Q) -C $(LIMINE_DIR)

$(ISO): $(KERN) $(LIMINE_CONF) | $(LIMINE_TOOL)
	$(call msg,ISO,$@)
	$(Q)rm -rf $(ISO_ROOT)
	$(Q)mkdir -p $(ISO_ROOT)/boot/limine $(ISO_ROOT)/EFI/BOOT
	$(Q)cp $(KERN) $(ISO_ROOT)/boot/kernel.elf
	$(Q)cp $(LIMINE_CONF) $(ISO_ROOT)/boot/limine/limine.conf
	$(Q)cp $(addprefix $(LIMINE_DIR)/,$(LIMINE_FILES)) $(ISO_ROOT)/boot/limine
	$(Q)cp $(LIMINE_DIR)/$(LIMINE_EFI) $(ISO_ROOT)/EFI/BOOT/
	$(Q)$(call quiet_run,xorriso -as mkisofs $(XORRISO_FLAGS) $(ISO_ROOT) -o $@)
	$(Q)$(call quiet_run,$(LIMINE_TOOL) bios-install $@)

run: $(ISO)
	$(QEMU) $(QEMU_COMMON)

run-log: $(ISO)
	$(QEMU) $(QEMU_COMMON) -d int,cpu_reset -D $(QEMU_LOG)

clean:
	$(call msg,CLEAN,build)
	$(Q)rm -rf build

distclean:
	$(call msg,CLEAN,$(DEPS))
	$(Q)rm -rf $(DEPS)

-include $(OBJS:.o=.d) $(LDSCRIPT:.ld=.d)

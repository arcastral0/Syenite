MODULE       := boot
BOOT_CFLAGS  := -target x86_64-unknown-windows -ffreestanding -fshort-wchar -mno-red-zone -nostdlib -fno-builtin -MMD -MP
BOOT_LD      := lld-link
BOOT_LDFLAGS := -subsystem:efi_application -entry:efi_main

BOOT_SRCS := $(shell find $(MODULE) -name "*.c")
BOOT_OBJS := $(patsubst $(MODULE)/%.c,$(BUILD_DIR)/$(MODULE)/%.o,$(BOOT_SRCS))

$(BUILD_DIR)/$(MODULE)/%.o: $(MODULE)/%.c
	@mkdir -p $(@D)
	$(CC) $(BOOT_CFLAGS) -c -o $@ $<

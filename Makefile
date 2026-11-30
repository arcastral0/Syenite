CC        := clang

BUILD_DIR := build
ISO_DIR   := $(BUILD_DIR)/iso

EFI_BIN  := $(BUILD_DIR)/BOOTX64.EFI
FAT_IMG  := $(BUILD_DIR)/Syenite.img
OS_IMAGE ?= $(BUILD_DIR)/Syenite.iso

OBJS :=

include boot/module.mk

DEPS := $(OBJS:.o=.d)

.PHONY: all clean run qemu

all: $(OS_IMAGE)

$(EFI_BIN): $(OBJS) | $(BUILD_DIR)
	$(BOOT_LD) $(BOOT_LDFLAGS) $(OBJS) -out:$@

$(FAT_IMG): $(EFI_BIN) | $(BUILD_DIR)
	dd if=/dev/zero of=$@ bs=1M count=64
	mformat -i $@ -F ::
	mmd -i $@ ::/EFI
	mmd -i $@ ::/EFI/BOOT
	mcopy -i $@ $< ::/EFI/BOOT

$(OS_IMAGE): $(FAT_IMG) | $(ISO_DIR)
	cp $< $(ISO_DIR)/
	xorriso -as mkisofs -R -f -e $(notdir $<) -no-emul-boot -o $@ $(ISO_DIR)

$(BUILD_DIR) $(ISO_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

run: qemu

qemu: $(OS_IMAGE)
	qemu-system-x86_64 \
		-drive file=$(OS_IMAGE),format=raw,media=cdrom \
		-bios /usr/share/edk2/ovmf/OVMF_CODE.fd \
		-smp 4 \
		-m 2G \

-include $(DEPS)
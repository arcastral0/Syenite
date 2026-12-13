CC        := clang

BUILD_DIR := build

BOOT 	  := $(BUILD_DIR)/BOOTX64.EFI

OS_IMAGE  ?= $(BUILD_DIR)/Syenite.img

SIZE_MIB  := 64MiB
ESP_START := 1MiB

OBJS :=

include boot/module.mk

DEPS := $(OBJS:.o=.d)

.PHONY: all clean run qemu

all: $(OS_IMAGE)

$(BOOT): $(OBJS) | $(BUILD_DIR)
	$(BOOT_LD) $(BOOT_LDFLAGS) $(OBJS) -out:$@

$(OS_IMAGE): $(BOOT) | $(BUILD_DIR)
	dd if=/dev/zero of=$@ bs=1M count=$(SIZE_MIB)

	parted -s $@ mklabel gpt
	parted -a optimal $@ mkpart ESP fat32 $(ESP_START) 100%
	parted -s $@ set 1 esp on

	mformat -i $@@@1M -F ::

	mmd -i $@@@1M ::/EFI 
	mmd -i $@@@1M ::/EFI/BOOT
	mcopy -i $@@@1M $(BOOT) ::/EFI/BOOT/BOOTX64.EFI
	
clean:
	rm -rf $(BUILD_DIR)

run: qemu

qemu: $(OS_IMAGE)
	qemu-system-x86_64 \
		-drive if=pflash,format=raw,readonly=on,file=/usr/share/edk2/ovmf/OVMF_CODE.fd \
		-drive format=raw,file=$(OS_IMAGE) \
		-smp 4 \
		-m 2G \

-include $(DEPS)

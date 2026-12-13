MODULE 		   := kernel
ARCH           := x86_64
KERNEL_CFLAGS  := -target x86_64-none-elf -ffreestanding -fno-builtin -MMD -MP \
                 -mno-red-zone -mcmodel=kernel -mno-sse -mno-sse2 -mno-mmx -mno-80387
KERNEL_LDFLAGS := -target x86_64-none-elf -nostdlib -fuse-ld=lld \
                  -Wl,-T,$(MODULE)/src/arch/$(ARCH)/linker-$(ARCH).ld

KERNEL_CSRCS   := $(shell find $(MODULE) -name "*.c")
KERNEL_COBJS   := $(patsubst $(MODULE)/%.c,$(BUILD_DIR)/$(MODULE)/%.o,$(KERNEL_CSRCS))

KERNEL_ASRCS   := $(shell find $(MODULE) -name "*.S")
KERNEL_AOBJS   := $(patsubst $(MODULE)/%.S,$(BUILD_DIR)/$(MODULE)/%.o,$(KERNEL_ASRCS))

KERNEL_OBJS    := $(KERNEL_COBJS) $(KERNEL_AOBJS)

KERNEL	       := $(BUILD_DIR)/kernel.elf

$(BUILD_DIR)/$(MODULE)/%.o: $(MODULE)/%.c
	@mkdir -p $(@D)
	$(CC) $(KERNEL_CFLAGS) -c -o $@ $<

$(BUILD_DIR)/$(MODULE)/%.o: $(MODULE)/%.S
	@mkdir -p $(@D)
	$(CC) $(KERNEL_CFLAGS) -c -o $@ $<

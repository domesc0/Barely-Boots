NAME		= barelyboot
VERSION		= 0.0.1

GREEN  := \033[1;32m
INVERT := \033[7;32m
RESET  := \033[0m

SRC_DIR		= src
BOOT_DIR	= $(SRC_DIR)/boot
KERNEL_DIR	= $(SRC_DIR)/kernel
INC_DIR		= $(SRC_DIR)/include
LINKER		= $(SRC_DIR)/linker.ld

BUILD_DIR	= bin
ISO_DIR		= iso
ISO_BOOT	= $(ISO_DIR)/boot
DRIVERS_DIR	= $(INC_DIR)/drivers
LIBS_DIR	= $(INC_DIR)/libs
ARCH_DIR	= $(SRC_DIR)/arch/

TARGET_ELF	= $(BUILD_DIR)/$(NAME).elf
TARGET_ISO	= $(BUILD_DIR)/$(NAME).iso

CC			= gcc
LD			= ld
AS			= nasm
GRUB_MKRESCUE = grub-mkrescue
QEMU		= qemu-system-i386

CFLAGS		= -m32 -ffreestanding -nostdlib -fno-pie -fno-pic -fno-stack-protector -mno-sse -mno-mmx -Wall -Wextra -Werror -g -O2 -I$(INC_DIR) -MMD -MP
# -m32					32-bit IA-32 mode
# -ffreestanding		no host OS, no standard libc
# -nostdlib				no linked libc
# -fno-pie -fno-pic		
# -fno-stack-protector
# -mno-sse -mno-mmx		no SSE/MMX instructions
# -Wall -Wextra -Werror	more warnings
# -g					debug simbols
# -O2					basic optimalisation
# -I$(INC_DIR)			searching for own headers in $(INC_DIR)
# -MMD -MP				automatic -d dependency files generation

ASFLAGS		= -f elf32 -g -F dwarf
# -f elf32				32-bit elf objectfile
# -g -F dwarf			debug info for asm files

LDFLAGS		= -T $(LINKER) --gc-sections -m elf_i386
# -T $(LINKER)			using own linker script for memorymaps
# -nostdlib				no standard system libraries
# -gc-sections			gc sections
# -m elf_i386			forcing i386

ASM_SRCS	= $(shell find $(ARCH_DIR) $(BOOT_DIR) $(KERNEL_DIR) $(DRIVERS_DIR) $(LIBS_DIR) -name '*.asm' 2>/dev/null | sort -u)
C_SRCS		= $(shell find $(ARCH_DIR) $(BOOT_DIR) $(KERNEL_DIR) $(DRIVERS_DIR) $(LIBS_DIR) -name '*.c' 2>/dev/null | sort -u)

ASM_OBJS	= $(patsubst $(SRC_DIR)/%.asm,$(BUILD_DIR)/%.o,$(ASM_SRCS))
C_OBJS		= $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(C_SRCS))

OBJS		= $(sort $(ASM_OBJS) $(C_OBJS))
DEPS		= $(C_OBJS:.o=.d)

.PHONY: all iso run debug clean
all: $(TARGET_ISO)
	@printf '%b\n' "$(INVERT) EVERYTHING SUCCESSFULLY COMPILED $(RESET)"

iso: $(TARGET_ISO)

run: all
	$(QEMU) -cdrom $(TARGET_ISO) -m 128M -serial stdio -no-reboot -no-shutdown

debug: all
	$(QEMU) -cdrom $(TARGET_ISO) -m 128M -serial stdio -no-reboot -no-shutdown -s -S

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(ISO_BOOT)/$(NAME).bin $(ISO_BOOT)/$(NAME).elf

$(TARGET_ISO): $(TARGET_ELF) $(ISO_BOOT)/grub/grub.cfg
	@mkdir -p $(ISO_BOOT)
	cp $(TARGET_ELF) $(ISO_BOOT)/$(NAME).bin
	$(GRUB_MKRESCUE) -o $(TARGET_ISO) $(ISO_DIR)

$(TARGET_ELF): $(OBJS) $(LINKER)
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

-include $(DEPS)

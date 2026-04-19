# Compiler
CC = gcc
AS = nasm
LD = ld

# Flags
CFLAGS = -m32 -ffreestanding -nostdlib -fno-builtin -fno-stack-protector -I.
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T linker.ld -nostdlib

# Source files
C_SOURCES = kernel.c drivers/screen.c drivers/keyboard.c fs.c string.c
ASM_SOURCES = ../boot/multiboot.asm
C_OBJECTS = $(C_SOURCES:.c=.o)
ASM_OBJECTS = multiboot.o
OBJECTS = $(C_OBJECTS) $(ASM_OBJECTS)

# Output
KERNEL = kernel.bin
ISO = ../surajOS.iso

all: $(ISO)

$(ISO): $(KERNEL)
	mkdir -p ../iso/boot/grub
	cp $(KERNEL) ../iso/boot/
	cp ../boot/grub/grub.cfg ../iso/boot/grub/
	grub-mkrescue -o $(ISO) ../iso/

$(KERNEL): $(OBJECTS)
	$(LD) $(LDFLAGS) -o $@ $^

multiboot.o: ../boot/multiboot.asm
	$(AS) $(ASFLAGS) $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(KERNEL) $(ISO)
	rm -rf ../iso

run: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -m 512M

debug: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -m 512M -s -S

.PHONY: all clean run debug
set -e

echo "[1/5] Enter kernel directory"
cd ~/Desktop/OS/myOS2/kernel

echo "[2/5] Assemble multiboot"
nasm -f elf32 multiboot.asm -o multiboot.o

echo "[3/5] Compile kernel C files"
gcc -m32 -ffreestanding -c kernel.c   -o kernel.o
gcc -m32 -ffreestanding -c screen.c   -o screen.o
gcc -m32 -ffreestanding -c ports.c    -o ports.o
gcc -m32 -ffreestanding -c keyboard.c -o keyboard.o
gcc -m32 -ffreestanding -c string.c   -o string.o
gcc -m32 -ffreestanding -c shell/shell.c -o shell.o
gcc -m32 -ffreestanding -c fs/fs.c    -o fs.o

echo "[4/5] Link kernel"
ld -m elf_i386 -T linker.ld \
  multiboot.o \
  kernel.o \
  screen.o \
  ports.o \
  keyboard.o \
  string.o \
  shell.o \
  fs.o \
  -o kernel.bin

echo "[5/5] Build ISO"
cd ~/Desktop/OS/myOS2
cp kernel/kernel.bin iso/boot/kernel.bin
cp boot/grub/grub.cfg iso/boot/grub/grub.cfg
grub-mkrescue -o surajOS.iso iso

echo "✔ Build completed successfully"


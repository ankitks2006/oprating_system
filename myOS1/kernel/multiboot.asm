; Multiboot header (required by GRUB)

[BITS 32]

section .multiboot
align 4

    dd 0x1BADB002        ; multiboot magic
    dd 0x00000000        ; flags
    dd -(0x1BADB002)     ; checksum
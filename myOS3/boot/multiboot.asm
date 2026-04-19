bits 32
section .multiboot
align 4

    dd 0x1BADB002              ; Magic number
    dd 0x00000003              ; Flags
    dd -(0x1BADB002 + 0x03)    ; Checksum

section .text
global start
extern kernel_main

start:
    mov esp, stack_top         ; Set up stack
    push ebx                   ; Multiboot info structure
    push eax                   ; Magic number
    call kernel_main           ; Call C kernel
    cli                        ; Disable interrupts
    hlt                        ; Halt CPU

section .bss
align 16
stack_bottom:
    resb 16384                 ; 16KB stack
stack_top:
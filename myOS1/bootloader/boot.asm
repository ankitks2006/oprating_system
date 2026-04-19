[BITS 16]
[ORG 0x7C00]

start:
    cli                     ; interrupts off

    ; --------------------
    ; Enable A20 line
    ; --------------------
    in al, 0x92
    or al, 2
    out 0x92, al

    ; --------------------
    ; Load GDT
    ; --------------------
    lgdt [gdt_descriptor]

    ; --------------------
    ; Enter protected mode
    ; --------------------
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp CODE_SEG:pm_start

; ============================
[BITS 32]
pm_start:
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000

    ; --------------------
    ; Jump to kernel (fixed address)
    ; --------------------
    jmp 0x100000

; ============================
gdt_start:
    dq 0x0000000000000000
    dq 0x00CF9A000000FFFF   ; code segment
    dq 0x00CF92000000FFFF   ; data segment
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEG equ 0x08
DATA_SEG equ 0x10

times 510 - ($ - $$) db 0
dw 0xAA55
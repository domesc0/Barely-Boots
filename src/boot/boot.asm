MBOOT_MAGIC equ 0x1BADB002
MBOOT_FLAGS equ (1 << 0) | (1 << 1)

section .multiboot
align 4
    dd MBOOT_MAGIC
    dd MBOOT_FLAGS
    dd -(MBOOT_MAGIC + MBOOT_FLAGS)

section .bss
align 16
    resb 16384
stack_top:

section .text
global _start
extern main

_start:
    cli
    mov esp, stack_top
    xor ebp, ebp
    call main

.hang:
    hlt
    jmp .hang
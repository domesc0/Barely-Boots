MBOOT_MAGIC     equ 0x1BADB002
MBOOT_PAGE_ALIGN equ (1 << 0)
MBOOT_MEM_INFO   equ (1 << 1)
MBOOT_FLAGS      equ MBOOT_PAGE_ALIGN | MBOOT_MEM_INFO
MBOOT_CHECKSUM   equ -(MBOOT_MAGIC + MBOOT_FLAGS)

section .multiboot
    align 4
    dd  MBOOT_MAGIC
    dd  MBOOT_FLAGS
    dd  MBOOT_CHECKSUM

section .bss
    align 16
    resb 16384
stack_top:

section .text
    global  _start
    extern  init

_start:
    cli                     ; clear interrupts

    mov     esp, stack_top  ; setup stack top
    xor     ebp, ebp        ; zeroing stack base

    push    ebx             ; arg2: Multiboot info struct pointer
    push    eax             ; arg1: Multiboot magic (0x2BADB002)
    call    init            ; calling init method (ref: kernel.c)
    add     esp, 8

.hang:
    hlt                     ; 
    jmp     .hang
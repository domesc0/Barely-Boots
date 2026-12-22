extern exception_handler

[bits 32]

section .text

global idt_flush
extern exception_handler

; void idt_flush(uint32_t idtr_ptr) — cdecl: argumentum [esp + 4]
idt_flush:
    mov eax, [esp + 4]
    lidt [eax]
    ret

%macro ISR_NOERRCODE 1
global isr%1
isr%1:
    push dword 0
    push dword %1
    jmp isr_common
%endmacro

%macro ISR_ERRCODE 1
global isr%1
isr%1:
    push dword %1
    jmp isr_common
%endmacro

ISR_NOERRCODE 0         ; #DE Divide Error
ISR_NOERRCODE 1         ; #DB Debug
ISR_NOERRCODE 2         ; NMI Interrupt
ISR_NOERRCODE 3         ; #BP Breakpoint
ISR_NOERRCODE 4         ; #OF Overflow
ISR_NOERRCODE 5         ; #BR BOUND Range Exceeded
ISR_NOERRCODE 6         ; #UD Invalid Opcode
ISR_NOERRCODE 7         ; #NM Device Not Available
ISR_ERRCODE   8         ; #DF Double Fault
ISR_NOERRCODE 9         ; Coprocessor Segment Overrun
ISR_ERRCODE   10        ; #TS Invalid TSS
ISR_ERRCODE   11        ; #NP Segment Not Present
ISR_ERRCODE   12        ; #SS Stack-Segment Fault
ISR_ERRCODE   13        ; #GP General Protection
ISR_ERRCODE   14        ; #PF Page Fault
ISR_NOERRCODE 15        ; Reserved
ISR_NOERRCODE 16        ; #MF x87 Floating-Point
ISR_ERRCODE   17        ; #AC Alignment Check
ISR_NOERRCODE 18        ; #MC Machine Check
ISR_NOERRCODE 19        ; #XM SIMD Floating-Point
ISR_NOERRCODE 20        ; #VE Virtualization
ISR_ERRCODE   21        ; #CP Control Protection
ISR_NOERRCODE 22        ; Reserved
ISR_NOERRCODE 23        ; Reserved
ISR_NOERRCODE 24        ; Reserved
ISR_NOERRCODE 25        ; Reserved
ISR_NOERRCODE 26        ; Reserved
ISR_NOERRCODE 27        ; Reserved
ISR_NOERRCODE 28        ; Reserved
ISR_NOERRCODE 29        ; Reserved
ISR_ERRCODE   30        ; #SX Security Exception
ISR_NOERRCODE 31        ; Reserved

isr_common:
    pusha
    mov ax, ds
    push eax

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    push esp
    call exception_handler
    add esp, 4

    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa
    add esp, 8
    iret

extern pit_handler

%macro IRQ 2
global irq%1
irq%1:
    push dword 0
    push dword %2
    jmp irq_common
%endmacro

IRQ 0, 32

irq_common:
    pusha
    mov ax, ds
    push eax

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    call pit_handler

    mov al, 0x20
    out 0x20, al

    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa
    add esp, 8
    iretd
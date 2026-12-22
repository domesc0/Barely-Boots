#include "idt.h"
#include "libs/types.h"
#include "libs/error/error.h"


static idt_entry_t idt[256];
static idtr_t idtr;

extern void isr0();
extern void isr1();
extern void isr2();
extern void isr3();
extern void isr4();
extern void isr5();
extern void isr6();
extern void isr7();
extern void isr8();
extern void isr9();
extern void isr10();
extern void isr11();
extern void isr12();
extern void isr13();
extern void isr14();
extern void isr15();
extern void isr16();
extern void isr17();
extern void isr18();
extern void isr19();
extern void isr20(); 
extern void isr21();
extern void isr22();
extern void isr23();
extern void isr24();
extern void isr25();
extern void isr26();
extern void isr27();
extern void isr28();
extern void isr29();
extern void isr30();
extern void isr31();

extern void irq0();

void idt_setgate(uint8_t vector, void* isr, uint8_t flags) {
    uint32_t addr = (uint32_t)isr;
    idt[vector].isr_low    = addr & 0xFFFF;
    idt[vector].kernel_cs  = 0x08;                          // ref. gdt_flush.asm jmp 0x08:.flush
    idt[vector].reserved   = 0;
    idt[vector].attributes = flags;
    idt[vector].isr_high   = (addr >> 16) & 0xFFFF;
}

int idt_init() {
    idtr.base  = (uint32_t)&idt[0];
    idtr.limit = sizeof(idt) - 1;

    idt_setgate(0, isr0, 0x8E);
    idt_setgate(1, isr0, 0x8E);
    idt_setgate(2, isr0, 0x8E);
    idt_setgate(3, isr0, 0x8E);
    idt_setgate(4, isr0, 0x8E);
    idt_setgate(5, isr0, 0x8E);
    idt_setgate(6, isr0, 0x8E);
    idt_setgate(7, isr0, 0x8E);
    idt_setgate(8, isr0, 0x8E);
    idt_setgate(9, isr0, 0x8E);
    idt_setgate(10, isr0, 0x8E);
    idt_setgate(11, isr0, 0x8E);
    idt_setgate(12, isr0, 0x8E);
    idt_setgate(13, isr0, 0x8E);
    idt_setgate(14, isr0, 0x8E);
    idt_setgate(15, isr0, 0x8E);
    idt_setgate(16, isr0, 0x8E);
    idt_setgate(17, isr0, 0x8E);
    idt_setgate(18, isr0, 0x8E);
    idt_setgate(19, isr0, 0x8E);
    idt_setgate(20, isr0, 0x8E);
    idt_setgate(21, isr0, 0x8E);
    idt_setgate(22, isr0, 0x8E);
    idt_setgate(23, isr0, 0x8E);
    idt_setgate(24, isr0, 0x8E);
    idt_setgate(25, isr0, 0x8E);
    idt_setgate(26, isr0, 0x8E);
    idt_setgate(27, isr0, 0x8E);
    idt_setgate(28, isr0, 0x8E);
    idt_setgate(29, isr0, 0x8E);
    idt_setgate(30, isr0, 0x8E);
    idt_setgate(31, isr0, 0x8E);

    idt_setgate(32, irq0, 0x8E);

    __asm__ volatile ("lidt %0" : : "m"(idtr));

    return 0;
}

void exception_handler(registers_t* r) {
    (void)r;
    error("CPU exception triggered by IDT", 0);
}
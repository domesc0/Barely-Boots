#include "pic.h"
#include "libs/types.h"
#include "libs/io/io.h"

int pic_remap(void) {
    uint8_t offset1 = 0x20;
    uint8_t offset2 = 0x28;
    uint8_t mm;
    uint8_t sm;

    mm = io_inb(PICM_DAT);
    sm = io_inb(PICS_DAT);

    // ICW1
    io_outb(PICM_COM, ICW1_INIT | ICW1_ICW4);
    io_wait();
    io_outb(PICS_COM, ICW1_INIT | ICW1_ICW4);
    io_wait();
    
    // ICW2
    io_outb(PICM_DAT, offset1);
    io_wait();
    io_outb(PICS_DAT, offset2);
    io_wait();

    // ICW3
    io_outb(PICM_DAT, ICW3_MASTER);
    io_wait();
    io_outb(PICS_DAT, ICW3_SLAVE);
    io_wait();

    // ICW4
    io_outb(PICM_DAT, ICW4_8086);
    io_wait();
    io_outb(PICS_DAT, ICW4_8086);
    io_wait();

    // RESTORE
    io_outb(PICM_DAT, mm);
    io_wait();
    io_outb(PICS_DAT, sm);
    io_wait();

    return 0;
}

void pic_eoi(uint8_t irq) {
    if (irq >= 8) {
        io_outb(PICS_COM, PIC_EOI);
    }
    io_outb(PICM_COM, PIC_EOI);
}

int pic_setmask(uint8_t irq) {
    uint16_t port = 0;
    uint8_t bit = 0;
    if (irq < 8) {
        port = PICM_DAT;
        bit = irq;
    } else {
        port = PICS_DAT;
        bit = irq - 8;
    }
    uint8_t mask = 0;
    mask = io_inb(port);
    mask = mask | (1u << bit);
    io_outb(port, mask);
    io_wait();
    return 0;
}

int pic_clearmask(uint8_t irq) {
    uint16_t port = 0;
    uint8_t bit = 0;
    if (irq < 8) {
        port = PICM_DAT;
        bit = irq;
    } else {
        port = PICS_DAT;
        bit = irq - 8;
    }
    uint8_t mask = 0;
    mask = io_inb(port);
    mask = mask & ~(1u << bit);
    io_outb(port, mask);
    io_wait();
    return 0;
}

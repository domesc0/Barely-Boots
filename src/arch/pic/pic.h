#ifndef PIC_H
#define PIC_H

#include "libs/types.h"

#define PICM_COM    0x20
#define PICM_DAT    0x21
#define PICS_COM    0xA0
#define PICS_DAT    0xA1

#define ICW1_ICW4   0x01
#define ICW1_INIT   0x10
#define ICW1_SINGLE 0x02
#define ICW3_MASTER 0x04
#define ICW3_SLAVE  0x02
#define ICW4_8086   0x01
#define PIC_EOI     0x20

int pic_remap(void);
void pic_eoi(uint8_t irq);

void pic_setmask(uint8_t irq);
void pic_clearmask(uint8_t irq);

#endif

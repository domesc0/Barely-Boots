#ifndef PIT_H
#define PIT_H

#include "libs/types.h"

#define PIT_DAT 0x40
#define PIT_COM 0x43

extern volatile uint32_t pit_ticks;

int pit_init(uint32_t freq);
void pit_handler(void);

#endif
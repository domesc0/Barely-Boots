#include "pit.h"
#include "libs/types.h"
#include "libs/io/io.h"
#include "libs/error/error.h"
#include "../pic/pic.h"

volatile uint32_t pit_ticks = 0;
static uint16_t calcDivisor(uint32_t freq);

int pit_init(uint32_t freq) {
    uint16_t divisor = calcDivisor(freq);

    uint8_t commandbyte = 0x34;

    io_outb(PIT_COM, commandbyte);
    io_wait();

    io_outb(PIT_DAT, divisor & 0x0F);
    io_wait();
    io_outb(PIT_DAT, (divisor >> 8) & 0x0F);
    io_wait();    

    return 0;
}



static uint16_t calcDivisor(uint32_t freq) {
    return (1193182 / freq);            // I dont fuckin care abt zerodiv error i think IDT can handle it
}

void pit_handler(void) {
    pit_ticks++;
    pic_eoi(0);
}
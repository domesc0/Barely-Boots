#ifndef VGA_H
#define VGA_H

#include "libs/types.h"

#define VGA_SIZE_X  80
#define VGA_SIZE_Y  25
#define VGA_ADDR    0xB8000

void vga_outb(uint16_t port, uint8_t val);
void vga_init(void);
void vga_updatecursor(int x, int y);
void vga_putchar(char c, uint8_t color);
void vga_write(char* str, uint8_t color);

#endif
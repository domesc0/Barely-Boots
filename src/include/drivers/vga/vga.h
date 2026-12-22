#ifndef VGA_H
#define VGA_H

#include "libs/types.h"

#define VGA_SIZE_X  80
#define VGA_SIZE_Y  25
#define VGA_ADDR    0xB8000

#define VGA_RED     0x0C
#define VGA_GREEN   0x0A
#define VGA_BLUE    0x0B
#define VGA_CYAN    0x0B
#define VGA_YELLOW  0x0E
#define VGA_WHITE   0x0F
#define VGA_GRAY    0x07

void vga_outb(uint16_t port, uint8_t val);
int vga_init(void);
void vga_updatecursor(int x, int y);
void vga_putchar(char c, uint8_t color);
void vga_clear(void);
void vga_print(const char* str, uint8_t color);
void vga_setcursor(int x, int y);
void vga_scroll(void);

#endif
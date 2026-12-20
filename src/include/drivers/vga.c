#include "vga.h"
#include "libs/types.h"

static uint16_t cursor_x = 0;
static uint16_t cursor_y = 0;
static uint16_t* const vga_buffer = (uint16_t*)VGA_ADDR;


void vga_outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void vga_init(){
    cursor_x = 0;
    cursor_y = 0;
}

void vga_updatecursor(int x, int y) {
    uint16_t pos = y * VGA_SIZE_X + x;

    vga_outb(0x3D4, 0x0F);
    vga_outb(0x3D5, (uint8_t)(pos & 0xFF));
    vga_outb(0x3D4, 0x0E);
    vga_outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void vga_putchar(char c, uint8_t color) {
    vga_buffer[cursor_y * VGA_SIZE_X + cursor_x] = (uint16_t)c | ((uint16_t)color << 8);
    cursor_x++;

    if (cursor_x >= VGA_SIZE_X) {       // handle line-break
        cursor_x = 0;
        cursor_y++;
    }

    vga_updatecursor(cursor_x, cursor_y);
}

void vga_write(char* str, uint8_t color) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        vga_putchar(str[i], color);
    }
}
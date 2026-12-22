#include "vga.h"
#include "libs/types.h"

static uint16_t cursor_x = 0;
static uint16_t cursor_y = 0;
static uint16_t* const vga_buffer = (uint16_t*)VGA_ADDR;


void vga_outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

int vga_init(){
    cursor_x = 0;
    cursor_y = 0;
    vga_clear();
    return 0;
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

    if (cursor_y >= VGA_SIZE_Y) {       // placeholder for scrolling
        cursor_x = 0;
        cursor_y = 0;
        //vga_scroll();
    }

    if (c == '\n') {                    // handle \n
        cursor_y++;
        cursor_x = 0;
        
    }


    vga_updatecursor(cursor_x, cursor_y);
}

void vga_clear() {
    for (int cursor_y = 0; cursor_y <= VGA_SIZE_Y; cursor_y++){
        for (int cursor_x = 0; cursor_x <= VGA_SIZE_X; cursor_x++){
            vga_putchar(' ', 0x00);
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

void vga_print(const char* str, uint8_t color) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        vga_putchar(str[i], color);
    }
}

void vga_setcursor(int x, int y) {
    cursor_x = x;
    cursor_y = y;
    vga_updatecursor(cursor_x, cursor_y);
}


void vga_scroll() {
    for (int y = 1; y < VGA_SIZE_Y; y++){
        for (int x = 0; x < VGA_SIZE_X; x++){
            vga_buffer[(y - 1) * VGA_SIZE_X + x] = vga_buffer[y * VGA_SIZE_X + x];
        }
    }
    int lastrow_start = (VGA_SIZE_Y - 1) * VGA_SIZE_X;
    for (int x = 0; x < VGA_SIZE_X; x++){
        vga_buffer[lastrow_start + x] = (uint16_t)' ' | ((uint16_t)VGA_GRAY << 8);
    }
    cursor_y = VGA_SIZE_Y - 1;
}

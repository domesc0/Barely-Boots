#include "panic.h"
#include "drivers/vga.h"

void panic(char* message) {
    vga_init();
    vga_clear();
    vga_print("\n", 0X0C);
    vga_print("====================\n", 0X0C);
    vga_print("!!! KERNEL PANIC !!!\n", 0X0C);
    vga_print("====================\n", 0X0C);

    vga_print("Error message: ", 0x0C);
    vga_print(message, 0x0F);

    while (1) {
        __asm__ volatile ("hlt");
    }

}
#include "panic.h"
#include "drivers/vga/vga.h"

void panic(const char* message) {
    vga_init();
    vga_clear();
    vga_print("\n", 0X00);

    vga_print("$$$$$$$\\   $$$$$$\\  $$\\   $$\\ $$$$$$\\  $$$$$$\\  ", 0x0C);
    vga_print("\n", 0X00);
    vga_print("$$  __$$\\ $$  __$$\\ $$$\\  $$ |\\_$$  _|$$  __$$\\ ", 0x0C);
    vga_print("\n", 0X00);
    vga_print("$$ |  $$ |$$ /  $$ |$$$$\\ $$ |  $$ |  $$ /  \\__|", 0x0C);
    vga_print("\n", 0X00);
    vga_print("$$$$$$$  |$$$$$$$$ |$$ $$\\$$ |  $$ |  $$ |      ", 0x0C);
    vga_print("\n", 0X00);
    vga_print("$$  ____/ $$  __$$ |$$ \\$$$$ |  $$ |  $$ |      ", 0x0C);
    vga_print("\n", 0X00);
    vga_print("$$ |      $$ |  $$ |$$ |\\$$$ |  $$ |  $$ |  $$\\ ", 0x0C);
    vga_print("\n", 0X00);
    vga_print("$$ |      $$ |  $$ |$$ | \\$$ |$$$$$$\\ \\$$$$$$  |", 0x0C);
    vga_print("\n", 0X00);
    vga_print("\\__|      \\__|  \\__|\\__|  \\__|\\______| \\______/ ", 0x0C);

    vga_print("\n\n", 0x00);

    vga_print("Error: ", 0x0C);
    vga_print(message, 0x0F);


    while (1) {
        __asm__ volatile ("hlt");
    }

}
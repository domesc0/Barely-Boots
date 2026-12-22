#include "panic.h"
#include "drivers/vga.h"

void panic(const char* message) {
    vga_init();
    vga_clear();
    vga_print("\n", 0X0C);

    vga_print("$$$$$$$\\   $$$$$$\\  $$\\   $$\\ $$$$$$\\  $$$$$$\\  \n", 0x0C);
    vga_print("$$  __$$\\ $$  __$$\\ $$$\\  $$ |\\_$$  _|$$  __$$\\ \n", 0x0C);
    vga_print("$$ |  $$ |$$ /  $$ |$$$$\\ $$ |  $$ |  $$ /  \\__|\n", 0x0C);
    vga_print("$$$$$$$  |$$$$$$$$ |$$ $$\\$$ |  $$ |  $$ |      \n", 0x0C);
    vga_print("$$  ____/ $$  __$$ |$$ \\$$$$ |  $$ |  $$ |      \n", 0x0C);
    vga_print("$$ |      $$ |  $$ |$$ |\\$$$ |  $$ |  $$ |  $$\\ \n", 0x0C);
    vga_print("$$ |      $$ |  $$ |$$ | \\$$ |$$$$$$\\ \\$$$$$$  |\n", 0x0C);
    vga_print("\\__|      \\__|  \\__|\\__|  \\__|\\______| \\______/ \n", 0x0C);

    vga_print("\n\n", 0x00);

    vga_print("Error message: ", 0x0C);
    vga_print(message, 0x0F);

    vga_print("\n", 0x00);

    vga_print("Errno: ", 0x0C);
    vga_print(message, 0x0F);

    while (1) {
        __asm__ volatile ("hlt");
    }

}
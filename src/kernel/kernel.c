#include "drivers/vga.h"
#include "libs/types.h"
#include "libs/types.h"


static void main(uint32_t mboot_magic, uint32_t mboot_info);

void init(uint32_t mboot_magic, uint32_t mboot_info) {
    if (mboot_magic != 0x2BADB002U) {               // validate multiboot magic (ref boot.asm MBOOT_MAGIC)
        return;
    }
    vga_init();
    vga_clear();

    vga_print("Hello world!\n", 0x0A);
    vga_print("Hello world!\n", 0x0B);
    vga_print("Hello world!\n", 0x0C);

    vga_scroll();

    

    while(true){
        main(mboot_magic, mboot_info);
    }
}

static void main(uint32_t mboot_magic, uint32_t mboot_info) {
    unused(mboot_magic);
    unused(mboot_info);
    
   

}
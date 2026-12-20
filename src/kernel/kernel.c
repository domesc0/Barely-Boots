#include "libs/types.h"
#include "drivers/vga.h"


static void main(uint32_t mboot_magic, uint32_t mboot_info);

void init(uint32_t mboot_magic, uint32_t mboot_info) {
    if (mboot_magic != 0x2BADB002U) {               // validate multiboot magic (ref boot.asm MBOOT_MAGIC)
        return;
    }
    vga_write("Its me its verity", 0x0B);

    while(true){
        main(mboot_magic, mboot_info);
    }
}

static void main(uint32_t mboot_magic, uint32_t mboot_info) {
    unused(mboot_magic);
    unused(mboot_info);
   

}
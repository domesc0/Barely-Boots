#include "drivers/vga.h"
#include "libs/types.h"
#include "libs/error.h"
#include "../arch/gdt/gdt.h"
#include "../arch/idt/idt.h"

static void main(uint32_t mboot_magic, uint32_t mboot_info);

void init(uint32_t mboot_magic, uint32_t mboot_info) {
    if (mboot_magic != 0x2BADB002U) {               // validate multiboot magic (ref boot.asm MBOOT_MAGIC)
        return;
    }
    vga_init();
    vga_print("[   VGA OK   ]\n", 0x0A);

    gdt_init();
    vga_print("[   GDT OK   ]\n", 0x0A);

    idt_init();
    vga_print("[   IDT OK   ]\n", 0x0A);

    __asm__ volatile ("int $0");

    while(true){
        main(mboot_magic, mboot_info);
    }
}

static void main(uint32_t mboot_magic, uint32_t mboot_info) {
    unused(mboot_magic);
    unused(mboot_info);
    
    


}

#include "kernel.h"
#include "drivers/vga/vga.h"
#include "libs/types.h"
#include "libs/error/error.h"
#include "libs/math/math.h"
#include "libs/string/string.h"
#include "../arch/gdt/gdt.h"
#include "../arch/idt/idt.h"
#include "../arch/pic/pic.h"
#include "../arch/pit/pit.h"



void init(uint32_t mboot_magic, uint32_t mboot_info) {
    int rc;

    rc = vga_init();
    if (rc != 0) {
        error(str_join_int("Error in VGA init, returned ", rc), 0);
    } else {
        vga_print("[   OK   ] Video Graphics Array", 0x0A);
        vga_print("\n", 0x00);
    }

    if (mboot_magic != 0x2BADB002U) {
        error("BAD MBOOT MAGIC", 0);
    } else {
        vga_print("[   OK   ] Multiboot magic", 0x0A);
        vga_print("\n", 0x00);
    }

    rc = gdt_init();
    if (rc != 0) {
        error(str_join_int("Error in GDT init, returned ", rc), 0);
    } else {
        vga_print("[   OK   ] Global Descriptor Table", 0x0A);
        vga_print("\n", 0x00);
    }

    rc = idt_init();
    if (rc != 0) {
        error(str_join_int("Error in IDT init, returned ", rc), 0);
    } else {
        vga_print("[   OK   ] Interrupt Descriptor Table", 0x0A);
        vga_print("\n", 0x00);
    }

    rc = pic_remap();
    if (rc != 0) {
        error(str_join_int("Error in PIC remap, returned ", rc), 0);
    } else {
        vga_print("[   OK   ] Programmable Interrupt Controller", 0x0A);
        vga_print("\n", 0x00);
    }

    rc = pit_init(100);
    if (rc != 0) {
        error(str_join_int("Error in PIT init, returned ", rc), 0);
    } else {
        vga_print("[   OK   ] Programmable Interval Timer", 0x0A);
        vga_print("\n", 0x00);
    }
 
    rc = pic_clearmask(0);
    if (rc != 0) {
        error(str_join_int("Error in PIC clearmask, returned ", rc), 0);
    } else {
        vga_print("[   OK   ] PIC Mask Cleared", 0x0A);
        vga_print("\n", 0x00);
    }





    vga_print("======================", 0x0B);
    vga_print("\n", 0x00);
    vga_print("WELCOME TO BARELYBOOTS", 0x0B);
    vga_print("\n", 0x00);
    vga_print("======================", 0x0B);
    vga_print("\n", 0x00);


    asm volatile ("sti");

    while(true){
        main(mboot_magic, mboot_info);
    }
}



void main(uint32_t mboot_magic, uint32_t mboot_info) {
    unused(mboot_magic);
    unused(mboot_info);

}
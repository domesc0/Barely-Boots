#include "drivers/vga.h"
#include "libs/types.h"
#include "libs/error.h"
#include "libs/math/math.h"
#include "libs/string/string.h"
#include "../arch/gdt/gdt.h"
#include "../arch/idt/idt.h"

typedef int (*init_fn_t)(void);

static void main(uint32_t mboot_magic, uint32_t mboot_info);
static void tryinit(const char *name, init_fn_t fn);

void init(uint32_t mboot_magic, uint32_t mboot_info) {
    if (mboot_magic != 0x2BADB002U) {
        error("MBOOT MAGIC DOESNT MACH", 0);
    }


    tryinit("VGA", vga_init);
    tryinit("GDT", gdt_init);
    tryinit("IDT", idt_init);

    int a = 42;
    const char *b = " test";

    const char *a_str = itoa(a);
    vga_print(str_join(a_str, b), 0x0F);


    while(true){
        main(mboot_magic, mboot_info);
    }
}

static void tryinit(const char *name, init_fn_t fn) {
    if (!fn) {
        error(name, 0);
        return;
    }

    int rc = fn();
    if (rc != 0) {
        error(name, rc);
        return;
    }

    vga_print("[   OK   ] ", 0x0B);
    vga_print(name, 0x0A);
    vga_print("\n", 0x0A);
}

static void main(uint32_t mboot_magic, uint32_t mboot_info) {
    unused(mboot_magic);
    unused(mboot_info);
}


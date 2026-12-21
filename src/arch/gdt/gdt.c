#include "gdt.h"
#include "libs/types.h"

static struct gdt_entry gdt[5];
static struct gdt_ptr gp;

extern void gdt_flush(uint32_t gdt_ptr_addr);

static void gdt_set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt[num].base_low       = (base & 0xFFFF);
    gdt[num].base_mid       = (base >> 16) & 0xFF;
    gdt[num].base_high      = (base >> 24) & 0xFF;

    gdt[num].limit_low      = (limit & 0xFFFF);
    gdt[num].granularity    = (limit >> 16) & 0x0F;
    gdt[num].granularity    |= (gran & 0xF0);
    gdt[num].access         = access;
}

int gdt_init() {
    gp.limit = (sizeof(struct gdt_entry) * 5) - 1;
    gp.base  = (uint32_t)&gdt;

    gdt_set_gate(0, 0, 0,          0,    0);    // Null descriptor
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF); // Kernel code (0x08)
    gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF); // Kernel data (0x10)
    gdt_set_gate(3, 0, 0xFFFFFFFF, 0xFA, 0xCF); // User code   (0x18)
    gdt_set_gate(4, 0, 0xFFFFFFFF, 0xF2, 0xCF); // User data   (0x20)

    gdt_flush((uint32_t)&gp);

    return 0;
}
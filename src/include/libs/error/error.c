#include "error.h"
#include "panic.h"
#include "drivers/vga/vga.h"
#include "../string/string.h"

void error(const char* message, int level) {
    switch (level) {
        case 0:
            panic(message);
            break;
        case 1:
            vga_print(str_join("[  ERRO  ] ", message), 0x0C);
            vga_print("\n", 0x00);
            break;
        case 2:
            vga_print(str_join("[  WARN  ] ", message), 0x0E);
            vga_print("\n", 0x00);
            break;
        default:
            // other errorlevels placeholder
    }
}
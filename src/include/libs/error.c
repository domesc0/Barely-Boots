#include "error.h"
#include "panic.h"

void error(const char* message, int level) {
    switch (level) {
        case 0:
            panic(message);
            break;
        default:
            // other errorlevels placeholder
    }
}
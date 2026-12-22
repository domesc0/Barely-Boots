#ifndef KERNEL_H
#define KERNEL_H

#include "libs/types.h"

typedef int (*init_fn_t)(void);

void main(uint32_t mboot_magic, uint32_t mboot_info);

#endif

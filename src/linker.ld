ENTRY(_start)

SECTIONS
{
    . = 1M;

    .text BLOCK(4K) : ALIGN(4K)
    {
        __kernel_start = .;
        KEEP(*(.multiboot))
        *(.text .text*)
    }

    .rodata BLOCK(4K) : ALIGN(4K)
    {
        *(.rodata .rodata*)
    }

    .data BLOCK(4K) : ALIGN(4K)
    {
        *(.data .data*)
    }

    .bss BLOCK(4K) : ALIGN(4K)
    {
        __bss_start = .;
        *(COMMON)
        *(.bss .bss*)
        . = ALIGN(16);
        __bss_end = .;

        . = ALIGN(16);
        __stack_bottom = .;
        . += 16K;
        __stack_top = .;
        __kernel_end = .;
    }

    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
    }
}
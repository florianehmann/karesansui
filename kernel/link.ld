ENTRY(_start)
MEMORY { ram (rwx) : ORIGIN = 0x80000000, LENGTH = 128K }
SECTIONS {
    .text   : {
        KEEP(*(.text.init))
        *(.text*)
    } > ram

    .rodata : { *(.rodata*) } > ram

    .data   : { *(.data*) *(.sdata .sdata.*) } > ram

    .bss (NOLOAD) : {
        __bss_start = .;
        *(.bss .bss.*) *(.sbss .sbss.*) *(COMMON)
        __bss_end = .;
    } > ram

    .stack (NOLOAD) : {
        . = ALIGN(16);
        . += 4K;
        __stack_top = .;
    } > ram
}

ENTRY(_start)
MEMORY { ram (rwx) : ORIGIN = 0x80000000, LENGTH = 128K }
SECTIONS {
    .text   : { *(.text*) }     > ram
    .rodata : { *(.rodata*) }   > ram
    .data   : { *(.data*) }     > ram
    .bss    : { *(.bss*) }      > ram
    . = ALIGN(16);
    . += 4K;
    _stack_top = .;
}

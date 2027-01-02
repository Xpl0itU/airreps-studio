MEMORY { M (rwx) : ORIGIN = 0x10000000, LENGTH = 0x200000 }
SECTIONS {
    .text 0x10000000 : { *(.text*) } > M
    .rodata : { *(.rodata*) } > M
    .data : { *(.data*) } > M
    .bss : { *(.bss*) *(COMMON) } > M
    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) *(.ARM.attributes*) *(.comment*) *(.note*) }
}

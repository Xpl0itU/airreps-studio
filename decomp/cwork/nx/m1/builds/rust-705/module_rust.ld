MEMORY { MP_FLASH (rx) : ORIGIN = 0x822f2e0, LENGTH = 0x1f80 }
SECTIONS {
    .text 0x822f2e0 : {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > MP_FLASH
    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) *(.ARM.attributes*) *(.comment*) *(.note*) }
}

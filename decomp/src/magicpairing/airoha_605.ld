MEMORY {
    MP_FLASH (rx) : ORIGIN = 0x0822FBF8, LENGTH = 0x1B7C /* 7,036 bytes: 605.27 AT+EAUDIO */
}

SECTIONS {
    .text 0x0822FBF8 : {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > MP_FLASH

    /DISCARD/ : {
        *(.ARM.exidx*)
        *(.ARM.attributes*)
        *(.comment*)
        *(.note*)
    }
}

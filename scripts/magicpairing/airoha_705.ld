MEMORY {
    MP_FLASH (rx) : ORIGIN = 0x0822F2E0, LENGTH = 0x1F80 /* 8,064 bytes: 705.59 AT+EAUDIO + AT+ENVDM */
}

SECTIONS {
    .text 0x0822F2E0 : {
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

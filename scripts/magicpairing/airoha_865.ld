MEMORY {
    MP_FLASH (rx) : ORIGIN = 0x0822F300, LENGTH = 0x1F80 /* 8,064 bytes: AT+EAUDIO + AT+ENVDM */
}

SECTIONS {
    .text 0x0822F300 : {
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

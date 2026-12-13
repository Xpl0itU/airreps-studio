/* Linker script for Airoha AB1561M Xtensa LX6 MagicPairing module.
 * Pass --defsym=__mp_vma=0x28131000 (H230) or --defsym=__mp_vma=0x28135000 (H20).
 * Enforces zero .data and zero .bss (runtime state lives in boot-zeroed DRAM anchor + fw_malloc).
 */

PROVIDE(__mp_vma = 0x28131000);

SECTIONS
{
    . = __mp_vma;

    .text : ALIGN(4)
    {
        *(.literal .literal.*)
        *(.text .text.*)
        *(.rodata .rodata.*)
        . = ALIGN(4);
    }

    _mp_end = .;

    .data :
    {
        *(.data .data.*)
    }
    ASSERT(SIZEOF(.data) == 0, "MagicPairing Xtensa module must have zero .data")

    .bss (NOLOAD) :
    {
        *(.bss .bss.* COMMON)
    }
    ASSERT(SIZEOF(.bss) == 0, "MagicPairing Xtensa module must have zero .bss")

    ASSERT((_mp_end - __mp_vma) <= 0x2000, "MagicPairing Xtensa module exceeds 8 KB expansion window")

    /DISCARD/ :
    {
        *(.comment)
        *(.xtensa.info)
        *(.xt.prop*)
        *(.xt.lit*)
        *(.eh_frame*)
        *(.note*)
    }
}

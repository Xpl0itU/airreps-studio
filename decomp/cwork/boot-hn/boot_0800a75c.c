/*
 * boot_0800a75c — boot region, flash 0x0800a75c, 132 bytes.
 * HAND-WRITTEN candidate (Task HN): clear one clock-gate bit
 * in the block at 0xA2020000. Argument low bits select the
 * register (arg&7 == 2 -> +0x288, == 5 -> +0x284) and the
 * field (arg&0x38 == 0x10 -> bit 0, == 0x18 -> bit 8,
 * == 0x28 -> bit 16); every path returns 0, non-matching
 * arguments write nothing. Tranche 1 failed this only on the
 * original's exit r3 under the old strict compare.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800a75c"), used))
uint32_t boot_0800a75c(uint32_t arg)
{
    uint32_t sel = arg & 7;
    uint32_t fld = arg & 0x38;
    uint32_t off, bit;
    if (sel == 2)
        off = 0x288;
    else if (sel == 5)
        off = 0x284;
    else
        return 0;
    if (fld == 0x10)
        bit = 0;
    else if (fld == 0x18)
        bit = 8;
    else if (fld == 0x28)
        bit = 16;
    else
        return 0;
    volatile uint32_t *p = (volatile uint32_t *)(0xA2020000u + off);
    *p = *p & ~(1u << bit);
    return 0;
}

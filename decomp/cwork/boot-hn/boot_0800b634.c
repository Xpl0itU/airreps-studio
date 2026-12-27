/*
 * boot_0800b634 — boot region, flash 0x0800b634, 28 bytes.
 * HAND-WRITTEN candidate (Task HN): set bit 3 of the word at
 * 0xA0070000, and bit 4 as well when the argument is zero
 * and the +4 word's bit 0 is set. Tranche 1 failed this only
 * on the original's r1 holding the +4 word (its load
 * destination) under the old strict compare.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800b634"), used))
void boot_0800b634(uint32_t arg)
{
    volatile uint32_t *p = (volatile uint32_t *)0xA0070000u;
    uint32_t v = p[0];
    if (arg == 0 && (p[1] & 1))
        v |= 0x10;
    p[0] = v | 8;
}

/*
 * fn_081df5c6 — S705 CM4 image, flash 0x081DF5C6, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   add.w r3, r0, #-0x80000000
 *   cmp.w r3, #0x20000000
 *   it lo
 *   movlo r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081df5c6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 + 0x80000000u;
    if (r3 < 0x20000000u)
        a0 = r3;
    return a0;
}

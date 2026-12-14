/*
 * fn_081df5ce — S865 CM4 image, flash 0x081df5ce, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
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

uint32_t fn_081df5ce(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 + 0x80000000u;

    if (r3 < 0x20000000u) {
        a0 = r3;
    }
    return a0;
}

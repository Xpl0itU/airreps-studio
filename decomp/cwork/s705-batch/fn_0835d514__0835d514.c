/*
 * fn_0835d514 — S705 CM4 image, flash 0x0835d514, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   and.w r3, r0, #3
 *   ands.w r0, r0, #3
 *   itt ne
 *   rsbne.w r0, r3, #4
 *   uxtbne r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835d514(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 & 3;
    uint32_t r0 = a0 & 3;
    if (r0 != 0) {
        r0 = 4 - r3;
        r0 &= 0xff;
    }
    return r0;
}

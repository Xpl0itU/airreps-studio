/*
 * fn_0835ae6c — S705 CM4 image, flash 0x0835ae6c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, r1, r0
 *   eor.w r0, r0, #0x10000000
 *   ubfx.w r0, r0, #0x1c, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835ae6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1;
    r0 = r1 - r0;
    r0 = r0 ^ 0x10000000;
    r0 = (r0 >> 0x1c) & 1;
    return r0;
}

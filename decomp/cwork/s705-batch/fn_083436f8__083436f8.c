/*
 * fn_083436f8 — S705 CM4 image, flash 0x083436f8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movw.w r3, #0x9c4
 *   udiv.w r3, r0, r3
 *   lsls r3, r3, #1
 *   uxth r3, r3
 *   cmp r3, #1
 *   itte hi
 *   subhi r3, #2
 *   uxthhi r0, r3
 *   movls r0, #0
 *   cmp r0, r1
 *   it hs
 *   movhs r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083436f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x9c4;
    r3 = a0 / r3;
    r3 <<= 1;
    r3 &= 0xffffu;
    uint32_t r0;
    if (r3 > 1) {
        r3 -= 2;
        r0 = r3 & 0xffffu;
    } else {
        r0 = 0;
    }
    if (r0 >= a1)
        r0 = a1;
    return r0;
}

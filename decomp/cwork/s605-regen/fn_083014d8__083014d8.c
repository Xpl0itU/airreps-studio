/*
 * fn_083014d8 — S605 CM4 image, flash 0x083014D8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   vmov.w r0, r1, d0
 *   vmov.w r2, s0
 *   bic.w r3, r1, #0x80000000
 *   vmov.w d0, r2, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083014d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r0 = r1;
    r2 = r0;
    r3 = r1 & 0x7fffffffu;
    return r0;
}

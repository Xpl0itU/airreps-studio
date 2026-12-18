/*
 * fn_081ca49a — S605 CM4 image, flash 0x081CA49A, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   mov.w r4, #0x380
 *   and.w r5, r1, #0x80000000
 *   bic.w r1, r1, #0x80000000
 *   b ext_081ca2e4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ca2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ca49a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    r4 = 0x380;
    r5 = a1 & 0x80000000u;
    a1 &= ~0x80000000u;
    return ext_081ca2e4(a0, a1, a2, a3);
}

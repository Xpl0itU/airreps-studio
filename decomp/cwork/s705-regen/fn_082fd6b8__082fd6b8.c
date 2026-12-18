/*
 * fn_082fd6b8 — S705 CM4 image, flash 0x082FD6B8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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

uint32_t fn_082fd6b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint64_t d0 = 0;
    uint32_t r0 = (uint32_t)d0;
    uint32_t r1 = (uint32_t)(d0 >> 32);
    uint32_t r2 = r0;
    uint32_t r3 = r1 & 0x7fffffffu;
    d0 = ((uint64_t)r3 << 32) | r2;
    (void)d0;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return r0;
}

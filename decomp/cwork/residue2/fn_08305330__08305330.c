/*
 * fn_08305330 — S865 CM4 image, flash 0x08305330, 18 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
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

uint32_t fn_08305330(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t s0 = 0; /* low word of d0 on entry, not an argument */
    uint32_t s1 = 0; /* high word of d0 on entry, not an argument */
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;

    r0 = s0; /* vmov.w r0, r1, d0 */
    r1 = s1;
    r2 = s0; /* vmov.w r2, s0 */
    r3 = r1 & ~0x80000000u; /* bic.w r3, r1, #0x80000000 */
    s0 = r2; /* vmov.w d0, r2, r3 */
    s1 = r3;
    (void)s0;
    (void)s1;
    return r0;
}

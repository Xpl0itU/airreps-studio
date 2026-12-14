/*
 * fn_082cf6ec — S865 CM4 image, flash 0x082cf6ec, 12 bytes.
 * Module: bt/dm2l/lm [bt/dm2l/lm]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, r1, r0
 *   eor.w r0, r0, #0x8000000
 *   ubfx.w r0, r0, #0x1b, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cf6ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a1 - a0;

    r0 = r0 ^ 0x08000000u;
    r0 = (r0 >> 0x1b) & 1u; /* ubfx.w r0, r0, #0x1b, #1 */
    return r0;
}

/*
 * fn_0835eab4 — S865 CM4 image, flash 0x0835eab4, 8 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, r0, r1
 *   bic.w r0, r0, #0xf0000000
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835eab4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - a1;

    r0 = r0 & ~0xf0000000u;
    return r0;
}

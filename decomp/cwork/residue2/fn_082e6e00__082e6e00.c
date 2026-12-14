/*
 * fn_082e6e00 — S865 CM4 image, flash 0x082e6e00, 12 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mul.w r0, r1, r0
 *   mul.w r0, r2, r0
 *   lsls r0, r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e6e00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a1 * a0;

    r0 = a2 * r0;
    r0 = r0 << 1;
    return r0;
}

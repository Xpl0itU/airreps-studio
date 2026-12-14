/*
 * fn_08303ab0 — S865 CM4 image, flash 0x08303ab0, 14 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   vmov.w r3, s0
 *   bic.w r3, r3, #0x80000000
 *   vmov.w s0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08303ab0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    /* s0 is not reachable from the integer registers; model it as a local. */
    uint32_t s0 = 0;
    uint32_t r3 = s0;

    r3 = r3 & 0x7fffffffu;
    s0 = r3;
    (void)s0;
    return a0;
}

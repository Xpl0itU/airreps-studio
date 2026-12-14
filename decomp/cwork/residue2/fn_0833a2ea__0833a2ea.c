/*
 * fn_0833a2ea — S865 CM4 image, flash 0x0833a2ea, 8 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bic.w r0, r0, #0x8000000
 *   rev r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833a2ea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 & ~0x08000000u;

    /* rev r0, r0 — byte reverse */
    r0 = ((r0 & 0x000000ffu) << 24) | ((r0 & 0x0000ff00u) << 8) |
         ((r0 & 0x00ff0000u) >> 8) | ((r0 & 0xff000000u) >> 24);
    return r0;
}

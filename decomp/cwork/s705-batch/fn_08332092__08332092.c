/*
 * fn_08332092 — S705 CM4 image, flash 0x08332092, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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

uint32_t fn_08332092(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 & ~0x8000000u;
    r0 = ((r0 & 0xffu) << 24) | ((r0 & 0xff00u) << 8) |
         ((r0 & 0xff0000u) >> 8) | ((r0 & 0xff000000u) >> 24);
    return r0;
}

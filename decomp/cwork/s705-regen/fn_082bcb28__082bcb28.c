/*
 * fn_082bcb28 — S705 CM4 image, flash 0x082BCB28, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ubfx.w r0, r1, #9, #1
 *   b ext_082bcafc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bcafc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bcb28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ((uint32_t)a1 >> 9) & 1u;
    return ext_082bcafc(r0, a1, a2, a3);
}

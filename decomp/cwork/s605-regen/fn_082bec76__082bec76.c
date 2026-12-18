/*
 * fn_082bec76 — S605 CM4 image, flash 0x082BEC76, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ubfx.w r0, r1, #6, #1
 *   b ext_082bec5c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bec76(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = ((a1 >> 6) & 1u);
    return ext_082bec5c(a0, a1, a2, a3);
}

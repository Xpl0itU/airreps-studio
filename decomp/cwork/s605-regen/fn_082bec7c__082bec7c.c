/*
 * fn_082bec7c — S605 CM4 image, flash 0x082bec7c, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ubfx.w r0, r1, #8, #1
 *   b ext_082bec5c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bec7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = (a1 >> 8) & 1u;
    return ext_082bec5c(a0, a1, a2, a3);
}

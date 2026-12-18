/*
 * fn_082befc4 — S605 CM4 image, flash 0x082BEFC4, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0x37
 *   b ext_082bef84
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bef84(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082befc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_082bef84(0x37u, a1, a2, a3);
}

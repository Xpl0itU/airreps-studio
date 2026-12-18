/*
 * fn_082befd8 — S605 CM4 image, flash 0x082BEFD8, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0x2c
 *   b ext_082bef84
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bef84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082befd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = 0x2c;
    return ext_082bef84(a0, a1, a2, a3);
}

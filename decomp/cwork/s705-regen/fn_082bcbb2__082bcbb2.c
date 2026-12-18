/*
 * fn_082bcbb2 — S705 CM4 image, flash 0x082BCBB2, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bfc.w r4, #9, #1
 *   b ext_082bcb90
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bcb90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bcbb2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    r4 &= ~(1u << 9);
    (void)r4;
    return ext_082bcb90(a0, a1, a2, a3);
}

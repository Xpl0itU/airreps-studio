/*
 * fn_0828162e — S705 CM4 image, flash 0x0828162e, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   and.w r0, r0, #7
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828162e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return a0 & 7;
}

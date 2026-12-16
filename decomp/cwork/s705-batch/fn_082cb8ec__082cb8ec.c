/*
 * fn_082cb8ec — S705 CM4 image, flash 0x082cb8ec, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #2
 *   adds r0, #0xc
 *   b.w ext_08301408
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301408(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cb8ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08301408(a0 + 0xc, 2, a2, a3);
}

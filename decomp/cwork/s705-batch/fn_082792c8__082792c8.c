/*
 * fn_082792c8 — S705 CM4 image, flash 0x082792c8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ubfx.w r0, r0, #0, #0x17
 *   orr.w r0, r0, #0x5c800000
 *   b.w ext_0827edc8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827edc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082792c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = (a0 & 0x7fffff) | 0x5c800000;
    return ext_0827edc8(r0, a1, a2, a3);
}

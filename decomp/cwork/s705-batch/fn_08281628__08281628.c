/*
 * fn_08281628 — S705 CM4 image, flash 0x08281628, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   and.w r0, r0, #0xf8
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08281628(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return a0 & 0xf8;
}

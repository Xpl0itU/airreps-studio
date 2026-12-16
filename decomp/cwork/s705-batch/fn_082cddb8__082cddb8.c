/*
 * fn_082cddb8 — S705 CM4 image, flash 0x082cddb8, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #3
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cddb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_082cd418(a0, 3, a2, a3);
}

/*
 * fn_082b4030 — S605 CM4 image, flash 0x082B4030, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #2
 *   b.w ext_082b4010
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b4010(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b4030(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a1 = 2;
    return ext_082b4010(a0, a1, a2, a3);
}

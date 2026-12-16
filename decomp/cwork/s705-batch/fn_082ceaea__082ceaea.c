/*
 * fn_082ceaea — S705 CM4 image, flash 0x082ceaea, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #4
 *   orr.w r1, r1, #8
 *   b.w ext_082ce896
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ce896(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ceaea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 4;
    uint32_t r1 = a1 | 8;
    return ext_082ce896(a0, r1, a2, r3);
}

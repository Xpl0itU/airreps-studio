/*
 * fn_082bed06 — S605 CM4 image, flash 0x082BED06, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * bfc.w r4, #8, #1
 * b ext_082becf0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082becf0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bed06(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    r4 = (r4 & ~0x00000100u) | ((r4 & 0x1u) << 8);
    return ext_082becf0(a0, a1, a2, a3);
}

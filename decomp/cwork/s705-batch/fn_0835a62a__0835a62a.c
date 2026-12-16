/*
 * fn_0835a62a — S705 CM4 image, flash 0x0835a62a, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #0xa
 *   b.w ext_08356fc8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356fc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835a62a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = 0xa, r2 = a2, r3 = a3;
    return ext_08356fc8(r0, r1, r2, r3);
}

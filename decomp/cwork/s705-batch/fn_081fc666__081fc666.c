/*
 * fn_081fc666 — S705 CM4 image, flash 0x081fc666, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #3
 *   movs r1, #0
 *   movs r0, #1
 *   b.w ext_08301768
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301768(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fc666(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 3;
    uint32_t r1 = 0;
    uint32_t r0 = 1;
    return ext_08301768(r0, r1, r2, a3);
}

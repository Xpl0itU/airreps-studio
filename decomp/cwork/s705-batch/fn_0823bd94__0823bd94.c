/*
 * fn_0823bd94 — S705 CM4 image, flash 0x0823bd94, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0x6c
 *   movs r1, #0
 *   b.w ext_08262838
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823bd94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0;
    uint32_t r2 = 0x6c;
    return ext_08262838(a0, r1, r2, a3);
}

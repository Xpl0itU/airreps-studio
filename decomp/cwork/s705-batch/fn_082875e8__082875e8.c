/*
 * fn_082875e8 — S705 CM4 image, flash 0x082875e8, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r1
 *   movs r1, #0x10
 *   b.w ext_082875a4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082875a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082875e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    return ext_082875a4(a0, 0x10, r2, a3);
}

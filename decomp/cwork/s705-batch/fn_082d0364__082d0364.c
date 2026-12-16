/*
 * fn_082d0364 — S705 CM4 image, flash 0x082d0364, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082d02d4
 *   movs r2, #0xc
 *   movs r1, #0
 *   bl ext_08262838
 *   pop.w {r3, lr}
 *   b.w ext_082d0088
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0088(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d02d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d0364(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082d02d4(a0, a1, a2, a3);
    r0 = ext_08262838(r0, 0, 0xc, a3);
    return ext_082d0088(r0, 0, 0xc, a3);
}

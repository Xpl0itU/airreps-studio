/*
 * fn_0821a2b0 — S705 CM4 image, flash 0x0821a2b0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r2, #0
 *   ite ne
 *   movne r3, r1
 *   moveq r3, #0
 *   str r3, [r0, #8]
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #8]
 *   movs r2, #1
 *   b.w ext_08302348
 *   .word 0x0607d6c2  @ pool +0x14
 *   .word 0x0833122c  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821a2b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = (a2 != 0) ? a1 : 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = r3;
    uint32_t r1 = 0x0607d6c2;
    uint32_t r0 = 0x0833122c;
    return ext_08302348(r0, r1, 1, r3);
}

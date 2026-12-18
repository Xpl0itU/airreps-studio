/*
 * fn_08304cf8 — S605 CM4 image, flash 0x08304CF8, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #4]
 *   b.w ext_08303cf6
 *   .word 0x14246eb4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08303cf6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08304cf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = *(uint32_t *)(uintptr_t)0x08304d00;
    return ext_08303cf6(a0, a1, a2, a3);
}

/*
 * fn_082977c8 — S705 CM4 image, flash 0x082977c8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   ldr r3, [r2]
 *   bic.w r3, r3, #0x7f
 *   orr.w r3, r3, #0x32
 *   str r3, [r2]
 *   bx lr
 *   .word 0xb100004c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082977c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0xb100004cu;
    r3 = (r3 & ~0x7fu) | 0x32u;
    *(uint32_t *)(uintptr_t)0xb100004cu = r3;
    return a0;
}

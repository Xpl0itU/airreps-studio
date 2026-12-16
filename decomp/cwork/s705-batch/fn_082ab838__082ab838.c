/*
 * fn_082ab838 — S705 CM4 image, flash 0x082ab838, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x10]
 *   movs r2, #1
 *   ldr r3, [r1, #4]
 *   lsl.w r0, r2, r0
 *   bic.w r3, r3, r0
 *   str r3, [r1, #4]
 *   bx lr
 *   .word 0x14241f20  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ab838(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x14241f20;
    uint32_t r2 = 1;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 4);
    uint32_t r0 = r2 << a0;
    r3 = r3 & ~r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 4) = r3;
    return r0;
}

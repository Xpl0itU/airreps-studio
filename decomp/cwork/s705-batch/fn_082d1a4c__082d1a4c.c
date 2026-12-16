/*
 * fn_082d1a4c — S705 CM4 image, flash 0x082d1a4c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   movw.w r2, #0x101c
 *   ldr r2, [r3, r2]
 *   ldr r1, [r2, #8]
 *   movw.w r2, #0x104b
 *   str r1, [r3, r2]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d1a4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04025b98;
    uint32_t r2 = 0x101c;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + r2);
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 8);
    r2 = 0x104b;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + r2) = r1;
    return a0;
}

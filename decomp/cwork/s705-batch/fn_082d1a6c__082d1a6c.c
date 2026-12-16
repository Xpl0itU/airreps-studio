/*
 * fn_082d1a6c — S705 CM4 image, flash 0x082d1a6c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #8]
 *   movw.w r3, #0x104f
 *   str r0, [r2, r3]
 *   bx lr
 *   .word 0x04025b98  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d1a6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x04025b98;
    uint32_t r3 = 0x104f;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + r3) = a0;
    return a0;
}

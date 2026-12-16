/*
 * fn_0835bc9c — S705 CM4 image, flash 0x0835bc9c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   mov.w r3, #-1
 *   str.w r3, [r2, #0x90c]
 *   ldr r2, [pc, #8]
 *   str r3, [r2]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x10
 *   .word 0x14209084  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835bc9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0xffffffffu;
    *(uint32_t *)((uint8_t *)(uintptr_t)0xb0010000 + 0x90c) = r3;
    *(uint32_t *)(uintptr_t)0x14209084 = r3;
    return r0;
}

/*
 * fn_082cc4a0 — S705 CM4 image, flash 0x082cc4a0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   lsrs r2, r0, #3
 *   ldr r1, [r3]
 *   and.w r0, r0, #7
 *   movs r3, #1
 *   lsls r3, r0
 *   ldrb r0, [r1, r2]
 *   bic.w r0, r0, r3
 *   strb r0, [r1, r2]
 *   bx lr
 *   .word 0x14244654  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cc4a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1, r2, r3;
    r3 = 0x14244654;
    r2 = a0 >> 3;
    r1 = *(uint32_t *)(uintptr_t)r3;
    a0 = a0 & 7;
    r3 = 1;
    r3 = r3 << a0;
    a0 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r2);
    a0 = a0 & ~r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r2) = (uint8_t)a0;
    return a0;
}

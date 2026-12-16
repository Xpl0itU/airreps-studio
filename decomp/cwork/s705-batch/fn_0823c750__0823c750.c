/*
 * fn_0823c750 — S705 CM4 image, flash 0x0823c750, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r2, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   ldr r3, [r2]
 *   add.w r4, r1, r3, lsl #3
 *   str r0, [r4, #4]
 *   movs r0, #1
 *   strb.w r0, [r1, r3, lsl #3]
 *   add r3, r0
 *   str r3, [r2]
 *   movs r0, #0
 *   pop {r4, pc}
 *   .word 0x1423a0a0  @ pool +0x1c
 *   .word 0x1423a190  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823c750(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;
    r2 = 0x1423a0a0;
    r1 = 0x1423a190;
    r3 = *(uint32_t *)(uintptr_t)r2;
    r4 = r1 + (r3 << 3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = a0;
    r0 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + (r3 << 3)) = (uint8_t)r0;
    r3 = r3 + r0;
    *(uint32_t *)(uintptr_t)r2 = r3;
    r0 = 0;
    return r0;
}

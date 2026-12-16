/*
 * fn_081dbac0 — S705 CM4 image, flash 0x081dbac0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3]
 *   cbnz r0, .L81dbad0_081dbac0
 *   ldr r2, [r3, #0x4c]
 *   orr.w r1, r2, r1, lsl #20
 *   str r1, [r3, #0x4c]
 *   bx lr
 * .L81dbad0_081dbac0:
 *   ldr r1, [r3, #0x4c]
 *   orr.w r1, r1, #0x10000
 *   str r1, [r3, #0x4c]
 *   str r2, [r3, #0x50]
 *   bx lr
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbac0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r2 = a2;
    uint32_t r1 = a1;
    if (a0 != 0) {
        r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c);
        r1 = r1 | 0x10000u;
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c) = r1;
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = r2;
        return a0;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c);
    r1 = r2 | (a1 << 20);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c) = r1;
    return a0;
}

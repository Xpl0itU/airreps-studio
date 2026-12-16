/*
 * fn_081cfd7c — S705 CM4 image, flash 0x081cfd7c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r1, #1
 *   ldr r3, [pc, #0x1c]
 *   bne .L81cfd90_081cfd7c
 *   cbnz r0, .L81cfd8a_081cfd7c
 *   ldr r2, [pc, #0x18]
 *   .L81cfd86_081cfd7c:
 *   str r2, [r3, #0x1c]
 *   bx lr
 *   .L81cfd8a_081cfd7c:
 *   ldr r2, [pc, #0x18]
 *   .L81cfd8c_081cfd7c:
 *   str r2, [r3, #0x4c]
 *   bx lr
 *   .L81cfd90_081cfd7c:
 *   cbnz r0, .L81cfd96_081cfd7c
 *   ldr r2, [pc, #0x14]
 *   b .L81cfd86_081cfd7c
 *   .L81cfd96_081cfd7c:
 *   ldr r2, [pc, #0x14]
 *   b .L81cfd8c_081cfd7c
 *   .word 0xa2090000  @ pool +0x20
 *   .word 0x01180117  @ pool +0x24
 *   .word 0x01480147  @ pool +0x28
 *   .word 0x00180017  @ pool +0x2c
 *   .word 0x00480047  @ pool +0x30
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cfd7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa2090000u;
    uint32_t r2;
    uint32_t r0 = a0;
    if (a1 != 1) {
        goto L81cfd90_081cfd7c;
    }
    if (r0 != 0) {
        goto L81cfd8a_081cfd7c;
    }
    r2 = 0x01180117u;
L81cfd86_081cfd7c:
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1c) = r2;
    return r0;
L81cfd8a_081cfd7c:
    r2 = 0x01480147u;
L81cfd8c_081cfd7c:
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c) = r2;
    return r0;
L81cfd90_081cfd7c:
    if (r0 != 0) {
        goto L81cfd96_081cfd7c;
    }
    r2 = 0x00180017u;
    goto L81cfd86_081cfd7c;
L81cfd96_081cfd7c:
    r2 = 0x00480047u;
    goto L81cfd8c_081cfd7c;
}

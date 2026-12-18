/*
 * fn_08213e98 — S605 CM4 image, flash 0x08213E98, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   movs r2, #0
 *   .L8213e9e_08213e98:
 *   uxtb r3, r2
 *   add.w r3, r3, r3, lsl #2
 *   add r3, r4
 *   adds r2, #1
 *   ldr.w r1, [r3, #1]
 *   cmp r0, r1
 *   bne .L8213e9e_08213e98
 *   ldrb r0, [r3]
 *   pop {r4, pc}
 *   .word 0x0830ce58
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08213e98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0;
    uint32_t r2 = 0;
    uint32_t r3 = 0;
    uint32_t r4 = 0;

    r4 = 0x0830ce58;
L8213e9e_08213e98:
    r3 = r2 & 0xffu;
    r3 = r3 + (r3 << 2);
    r3 = r3 + r4;
    r2 = r2 + 1;
    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 1);
    if (a0 != r1) goto L8213e9e_08213e98;
    return (uint32_t)*(uint8_t *)(uintptr_t)r3;
}

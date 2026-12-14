/*
 * fn_082ed6ae — S865 CM4 image, flash 0x082ed6ae, 30 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r4, r0
 *   movs r0, #0
 *   mov r3, r0
 * .L82ed6b6_082ed6ae:
 *   cmp r3, r2
 *   blt .L82ed6bc_082ed6ae
 *   pop {r4, r5, r6, pc}
 * .L82ed6bc_082ed6ae:
 *   ldrh.w r6, [r4, r3, lsl #1]
 *   ldrh.w r5, [r1, r3, lsl #1]
 *   adds r3, #1
 *   smlabb.w r0, r6, r5, r0
 *   b .L82ed6b6_082ed6ae
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ed6ae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = 0;
    uint32_t r3 = 0;
    uint32_t r6;
    uint32_t r5;

L82ed6b6_082ed6ae:
    if ((int32_t)r3 < (int32_t)a2) {
        goto L82ed6bc_082ed6ae;
    }
    return r0;

L82ed6bc_082ed6ae:
    r6 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + (r3 << 1));
    r5 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 1));
    r3 = r3 + 1;
    /* smlabb.w r0, r6, r5, r0 — signed 16x16 into 32, then add */
    r0 = (uint32_t)((int32_t)(int16_t)(uint16_t)r6 * (int32_t)(int16_t)(uint16_t)r5) + r0;
    goto L82ed6b6_082ed6ae;
}

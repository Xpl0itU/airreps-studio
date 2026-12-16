/*
 * fn_08315136 — S705 CM4 image, flash 0x08315136, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {lr}
 *   stm r0!, {r1, r2, r3, r4, r5, r6, r7}
 *   lsls r7, r7, #0xf
 *   add r4, sp, #0x3fc
 *   bne .L8315144_08315136
 * .L8315140_08315136:
 *   blt .L8315140_08315136
 *   ldr r7, [r7, #0x1c]
 * .L8315144_08315136:
 *   ldrb r2, [r0, r0]
 *   cmp r7, #3
 *   b ext_0831494e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0831494e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08315136(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    *(uint32_t *)(uintptr_t)r0 = r1; r0 += 4;
    *(uint32_t *)(uintptr_t)r0 = r2; r0 += 4;
    *(uint32_t *)(uintptr_t)r0 = r3; r0 += 4;
    *(uint32_t *)(uintptr_t)r0 = r4; r0 += 4;
    *(uint32_t *)(uintptr_t)r0 = r5; r0 += 4;
    *(uint32_t *)(uintptr_t)r0 = r6; r0 += 4;
    *(uint32_t *)(uintptr_t)r0 = r7; r0 += 4;
    r7 = r7 << 0xf;
    if (r7 != 0) goto L8315144_08315136;
L8315140_08315136:
    if ((int32_t)r7 < 0) goto L8315140_08315136;
    r7 = *(uint32_t *)((uint8_t *)(uintptr_t)r7 + 0x1c);
L8315144_08315136:
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r0);
    return ext_0831494e(r0, r1, r2, r3);
}

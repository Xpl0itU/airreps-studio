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
 *   .L8315140_08315136:
 *   blt .L8315140_08315136
 *   ldr r7, [r7, #0x1c]
 *   .L8315144_08315136:
 *   ldrb r2, [r0, r0]
 *   cmp r7, #3
 *   b ext_0831494e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0831494e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08315136(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uintptr_t sp = 0;

    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x0) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x4) = a2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x8) = a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r5;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x14) = r6;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = r7;
    a0 += 0x1c;

    r7 = r7 << 0xf;
    r4 = (uint32_t)(sp + 0x3fc);

    if (r7 != 0) {
        goto L8315144_08315136;
    }

L8315140_08315136:
    if ((int32_t)r7 < 0) {
        goto L8315140_08315136;
    }
    r7 = *(uint32_t *)((uint8_t *)(uintptr_t)r7 + 0x1c);

L8315144_08315136:
    a2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + a0);
    return ext_0831494e(a0, a1, a2, a3);
}

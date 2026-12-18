/*
 * fn_08319052 — S605 CM4 image, flash 0x08319052, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {lr}
 *   stm r0!, {r1, r2, r3, r4, r5, r6, r7}
 *   lsls r7, r7, #0xf
 *   add r4, sp, #0x3fc
 *   bne .L8319060_08319052
 *   .L831905c_08319052:
 *   blt .L831905c_08319052
 *   ldr r7, [r7, #0x1c]
 *   .L8319060_08319052:
 *   ldrb r2, [r0, r0]
 *   cmp r7, #3
 *   b ext_0831886a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0831886a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08319052(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t sp = 0;

    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x00) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x04) = a2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x08) = a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x0c) = r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r5;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x14) = r6;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = r7;
    a0 += 0x1c;

    r7 <<= 15;
    r4 = sp + 0x3fc;
    (void)r4;

    if (r7 != 0)
        goto L8319060_08319052;

L831905c_08319052:
    if ((int32_t)r7 < 0)
        goto L831905c_08319052;

    r7 = *(uint32_t *)((uint8_t *)(uintptr_t)r7 + 0x1c);

L8319060_08319052:
    a2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + a0);

    return ext_0831886a(a0, a1, a2, a3);
}

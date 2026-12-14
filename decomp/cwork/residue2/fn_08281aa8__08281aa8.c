/*
 * fn_08281aa8 — S865 CM4 image, flash 0x08281aa8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   subs r3, r0, #1
 *   subs r1, #1
 *   adds r0, #0xf
 * .L8281ab0_08281aa8:
 *   cmp r3, r0
 *   bne .L8281ab6_08281aa8
 *   pop {r4, pc}
 * .L8281ab6_08281aa8:
 *   ldrb.w r2, [r3, #1]!
 *   ldrb.w r4, [r1, #1]!
 *   eors r2, r4
 *   strb r2, [r3]
 *   b .L8281ab0_08281aa8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08281aa8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 - 1;
    uint32_t r1 = a1 - 1;
    uint32_t r0 = a0 + 0xf;
    uint32_t r2;
    uint32_t r4;

L8281ab0_08281aa8:
    if (r3 != r0) {
        goto L8281ab6_08281aa8;
    }
    return r0;

L8281ab6_08281aa8:
    r3 = r3 + 1; /* ldrb.w r2, [r3, #1]! */
    r2 = *(uint8_t *)(uintptr_t)r3;
    r1 = r1 + 1; /* ldrb.w r4, [r1, #1]! */
    r4 = *(uint8_t *)(uintptr_t)r1;
    r2 = r2 ^ r4;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    goto L8281ab0_08281aa8;
}

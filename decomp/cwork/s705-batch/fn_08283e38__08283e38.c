/*
 * fn_08283e38 — S705 CM4 image, flash 0x08283e38, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r2, [pc, #0x1c]
 *   mov r3, r0
 *   ldr r0, [r2]
 * .L8283e40_08283e38:
 *   cbnz r0, .L8283e44_08283e38
 * .L8283e42_08283e38:
 *   pop {r4, pc}
 * .L8283e44_08283e38:
 *   ldrh r4, [r0, #0xc]
 *   ldr r2, [r0]
 *   cmp r4, r1
 *   bne .L8283e52_08283e38
 *   ldrh r4, [r0, #0x10]
 *   cmp r4, r3
 *   beq .L8283e42_08283e38
 * .L8283e52_08283e38:
 *   mov r0, r2
 *   b .L8283e40_08283e38
 *   .word 0x142413e5  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08283e38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x142413e5;
    uint32_t r3 = a0;
    uint32_t r4;
    uint32_t r2;
L8283e40_08283e38:
    if (r0 == 0)
        goto L8283e42_08283e38;
L8283e44_08283e38:
    r4 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r0);
    if (r4 != a1)
        goto L8283e52_08283e38;
    r4 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x10);
    if (r4 == r3)
        goto L8283e42_08283e38;
L8283e52_08283e38:
    r0 = r2;
    goto L8283e40_08283e38;
L8283e42_08283e38:
    return r0;
}

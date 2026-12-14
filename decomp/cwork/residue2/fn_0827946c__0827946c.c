/*
 * fn_0827946c — S865 CM4 image, flash 0x0827946c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   movs r3, #0
 * .L8279470_0827946c:
 *   cmp r3, #0x10
 *   bne .L8279476_0827946c
 *   pop {r4, r5, pc}
 * .L8279476_0827946c:
 *   ldrb r4, [r0, r3]
 *   ldrb r5, [r1, r3]
 *   eors r4, r5
 *   strb r4, [r2, r3]
 *   adds r3, #1
 *   b .L8279470_0827946c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827946c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4;
    uint32_t r5;

L8279470_0827946c:
    if (r3 != 0x10) {
        goto L8279476_0827946c;
    }
    return a0;

L8279476_0827946c:
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    r5 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + r3);
    r4 = r4 ^ r5;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + r3) = (uint8_t)r4;
    r3 = r3 + 1;
    goto L8279470_0827946c;
}

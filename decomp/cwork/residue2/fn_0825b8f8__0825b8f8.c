/*
 * fn_0825b8f8 — S865 CM4 image, flash 0x0825b8f8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   movs r3, #0
 *   movs r5, #0x2a
 * .L825b8fe_0825b8f8:
 *   cmp r3, r2
 *   bne .L825b904_0825b8f8
 *   pop {r4, r5, r6, pc}
 * .L825b904_0825b8f8:
 *   ldrb r4, [r0, r3]
 *   sub.w r6, r4, #0x30
 *   cmp r6, #0x4a
 *   ite hi
 *   strbhi r5, [r1, r3]
 *   strbls r4, [r1, r3]
 *   adds r3, #1
 *   b .L825b8fe_0825b8f8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825b8f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r5 = 0x2a;
    uint32_t r4;
    uint32_t r6;

L825b8fe_0825b8f8:
    if (r3 != a2) {
        goto L825b904_0825b8f8;
    }
    return a0;

L825b904_0825b8f8:
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    r6 = r4 - 0x30;
    if (r6 > 0x4a) {
        *(uint8_t *)((uint8_t *)(uintptr_t)a1 + r3) = (uint8_t)r5;
    } else {
        *(uint8_t *)((uint8_t *)(uintptr_t)a1 + r3) = (uint8_t)r4;
    }
    r3 = r3 + 1;
    goto L825b8fe_0825b8f8;
}

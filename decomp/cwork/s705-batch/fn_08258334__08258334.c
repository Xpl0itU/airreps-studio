/*
 * fn_08258334 — S705 CM4 image, flash 0x08258334, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   movs r3, #0
 *   movs r5, #0x2a
 *   .L825833a_08258334:
 *   cmp r3, r2
 *   bne .L8258340_08258334
 *   pop {r4, r5, r6, pc}
 *   .L8258340_08258334:
 *   ldrb r4, [r0, r3]
 *   sub.w r6, r4, #0x30
 *   cmp r6, #0x4a
 *   ite hi
 *   strbhi r5, [r1, r3]
 *   strbls r4, [r1, r3]
 *   adds r3, #1
 *   b .L825833a_08258334
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08258334(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2;
    uint32_t r3 = 0;
    uint32_t r4, r6;
    uint32_t r5 = 0x2a;
    for (;;) {
        if (r3 == r2) return r0;
        r4 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r3);
        r6 = r4 - 0x30;
        if (r6 > 0x4a)
            *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r3) = (uint8_t)r5;
        else
            *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r3) = (uint8_t)r4;
        r3 = r3 + 1;
    }
}

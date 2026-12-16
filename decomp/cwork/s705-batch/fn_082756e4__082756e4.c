/*
 * fn_082756e4 — S705 CM4 image, flash 0x082756e4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   movs r3, #0
 *   .L82756e8_082756e4:
 *   cmp r3, #0x10
 *   bne .L82756ee_082756e4
 *   pop {r4, r5, pc}
 *   .L82756ee_082756e4:
 *   ldrb r4, [r0, r3]
 *   ldrb r5, [r1, r3]
 *   eors r4, r5
 *   strb r4, [r2, r3]
 *   adds r3, #1
 *   b .L82756e8_082756e4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082756e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    while (r3 != 0x10) {
        uint32_t r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
        uint32_t r5 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + r3);
        r4 ^= r5;
        *(uint8_t *)((uint8_t *)(uintptr_t)a2 + r3) = (uint8_t)r4;
        r3 += 1;
    }
    return a0;
}

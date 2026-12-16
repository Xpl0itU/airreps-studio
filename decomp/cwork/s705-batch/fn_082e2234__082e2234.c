/*
 * fn_082e2234 — S705 CM4 image, flash 0x082e2234, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r2, .L82e224a_082e2234
 *   cmp r1, #0xb
 *   bne .L82e224a_082e2234
 *   ldr r3, [pc, #0x10]
 *   str.w r3, [r0, #0xb4]
 *   ldr r3, [r0, #0x10]
 *   ldrb r1, [r3, #0x12]
 *   bfi.w r1, r2, #0, #1
 *   strb r1, [r3, #0x12]
 * .L82e224a_082e2234:
 *   bx lr
 *   .word 0x04021c0d  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2234(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 != 0 || a1 != 0xb) {
        return a0;
    }
    uint32_t r3 = 0x04021c0d;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xb4) = r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x12);
    r1 = (r1 & ~1u) | (a2 & 1u);
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x12) = (uint8_t)r1;
    return a0;
}

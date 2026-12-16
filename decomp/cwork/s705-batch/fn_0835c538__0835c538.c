/*
 * fn_0835c538 — S705 CM4 image, flash 0x0835c538, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L835c550_0835c538
 *   cmp r1, #6
 *   bne .L835c550_0835c538
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r0, #0x10]
 *   str.w r3, [r0, #0xb4]
 *   ldrb r3, [r2, #0x13]
 *   orr.w r3, r3, #1
 *   strb r3, [r2, #0x13]
 *   .L835c550_0835c538:
 *   bx lr
 *   .word 0x04021bf9  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835c538(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 1 && a1 == 6) {
        uint32_t r3 = 0x04021bf9;
        uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xb4) = r3;
        uint8_t b = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x13);
        b |= 1;
        *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x13) = b;
    }
    return a0;
}

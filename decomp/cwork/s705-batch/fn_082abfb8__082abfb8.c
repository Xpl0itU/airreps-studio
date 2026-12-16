/*
 * fn_082abfb8 — S705 CM4 image, flash 0x082abfb8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldrb.w r0, [r3, #0x270]
 *   ands.w r0, r0, #2
 *   beq .L82abfd2_082abfb8
 *   ldrb.w r3, [r3, #0x280]
 *   tst.w r3, #2
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0xff
 * .L82abfd2_082abfb8:
 *   bx lr
 *   .word 0x14241f20  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082abfb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241f20;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x270);
    r0 = r0 & 2;
    if (r0 != 0) {
        r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x280);
        if ((r3 & 2) == 0) {
            r0 = 1;
        } else {
            r0 = 0xff;
        }
    }
    return r0;
}

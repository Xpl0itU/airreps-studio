/*
 * fn_082ab820 — S705 CM4 image, flash 0x082ab820, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r1]
 *   cmp r3, #1
 *   bne .L82ab832_082ab820
 *   ldr r2, [pc, #0xc]
 *   lsl.w r0, r3, r0
 *   ldr r3, [r2, #4]
 *   orrs r3, r0
 *   str r3, [r2, #4]
 * .L82ab832_082ab820:
 *   bx lr
 *   .word 0x14241f20  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ab820(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = *(uint8_t *)(uintptr_t)a1;
    if (r3 == 1) {
        uint32_t r2 = 0x14241f20;
        r0 = r3 << r0;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
        r3 = r3 | r0;
        *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r3;
    }
    return r0;
}

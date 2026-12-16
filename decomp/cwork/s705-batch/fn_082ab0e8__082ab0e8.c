/*
 * fn_082ab0e8 — S705 CM4 image, flash 0x082ab0e8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   str.w r0, [r3, #0x230]
 *   str.w r1, [r3, #0x234]
 *   str.w r2, [r3, #0x238]
 *   movs r2, #1
 *   str.w r2, [r3, #0x244]
 * .L82ab0fc_082ab0e8:
 *   ldr.w r2, [r3, #0x24c]
 *   lsls r2, r2, #0x1e
 *   bmi .L82ab0fc_082ab0e8
 *   bx lr
 *   .word 0xb0010000  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ab0e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x230) = a0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x234) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x238) = a2;
    uint32_t r2 = 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x244) = r2;
L82ab0fc_082ab0e8:
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x24c);
    r2 <<= 30;
    if ((r2 & 0x80000000u) != 0) {
        goto L82ab0fc_082ab0e8;
    }
    return a0;
}

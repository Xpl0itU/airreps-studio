/*
 * fn_08315fb2 — S605 CM4 image, flash 0x08315FB2, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r1, r2, r3, r4, r5, r6, r7, lr}
 *   ble .L8315fb2_08315fb2
 *   stm r4!, {r3, r4, r5, r6, r7}
 *   adr r2, #0x3ec
 *   vrhadd.s8 d1, d0, d10
 *   strb.w r8, [r1], #-1
 *   adds r3, r0, r0
 *   lsls r2, r0, #0x10
 *   pop {r1, r2, r3, r4, r5, r6, r7, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08315fb2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t d0 = 0;
    uint32_t d1 = 0;
    uint32_t d10 = 0;
    r2 = 0x3ec;
    r1 = r1 - 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1) = (uint8_t)r8;
    r3 = r0 + r0;
    r2 = r0 << 16;
    r4 = r4 + 20;
    return r0;
}

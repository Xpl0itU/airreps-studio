/*
 * fn_08312096 — S705 CM4 image, flash 0x08312096, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   .L8312096_08312096:
 *   push {r1, r2, r3, r4, r5, r6, r7, lr}
 *   ble .L8312096_08312096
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

uint32_t fn_08312096(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;

    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x0) = a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x4) = r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x8) = r5;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xc) = r6;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x10) = r7;
    r4 = r4 + 0x14;
    a2 = 0x0831248cU;
    *(uint8_t *)(uintptr_t)a1 = (uint8_t)r8;
    a1 = a1 - 1;
    a3 = a0 + a0;
    a2 = a0 << 16;
    return a0;
}

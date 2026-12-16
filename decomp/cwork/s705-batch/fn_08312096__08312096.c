/*
 * fn_08312096 — S705 CM4 image, flash 0x08312096, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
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
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0;
L8312096_08312096:
    if ((int32_t)r0 <= (int32_t)r1) goto L8312096_08312096;
    *(uint32_t *)(uintptr_t)r4 = r3; r4 += 4;
    *(uint32_t *)(uintptr_t)r4 = r4; r4 += 4;
    *(uint32_t *)(uintptr_t)r4 = r5; r4 += 4;
    *(uint32_t *)(uintptr_t)r4 = r6; r4 += 4;
    *(uint32_t *)(uintptr_t)r4 = r7; r4 += 4;
    r2 = 0x0831248a;
    *(uint8_t *)(uintptr_t)r1 = (uint8_t)r8;
    r1 -= 1;
    r3 = r0 + r0;
    r2 = r0 << 0x10;
    return r0;
}

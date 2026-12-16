/*
 * fn_08282668 — S705 CM4 image, flash 0x08282668, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r2, [pc, #0x18]
 *   add r1, r0
 *   movs r3, #0xff
 * .L8282670_08282668:
 *   cmp r0, r1
 *   bne .L828267a_08282668
 *   mvns r0, r3
 *   uxtb r0, r0
 *   pop {r4, pc}
 * .L828267a_08282668:
 *   ldrb.w r4, [r0], #1
 *   eors r3, r4
 *   ldrb r3, [r2, r3]
 *   b .L8282670_08282668
 *   .word 0x083251b2  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08282668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1 + r0;
    uint32_t r2 = 0x083251b2;
    uint32_t r3 = 0xff;
    uint32_t r4;
L8282670_08282668:
    if (r0 == r1) {
        r0 = ~r3;
        r0 = r0 & 0xff;
        return r0;
    }
L828267a_08282668:
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)r0);
    r0 += 1;
    r3 ^= r4;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + r3);
    goto L8282670_08282668;
}

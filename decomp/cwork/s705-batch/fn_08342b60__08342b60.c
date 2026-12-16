/*
 * fn_08342b60 — S705 CM4 image, flash 0x08342b60, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x1c]
 *   ldrh r2, [r0, #0x10]
 *   ldr.w r4, [r3, #0x104]
 *   ldr r3, [r0]
 *   lsls r2, r2, #1
 * .L8342b6e_08342b60:
 *   add r3, r2
 *   bic.w r3, r3, #0xf0000000
 *   subs r1, r3, r4
 *   lsls r1, r1, #4
 *   bmi .L8342b6e_08342b60
 *   str r3, [r0]
 *   pop {r4, pc}
 *   .word 0xb0010000  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08342b60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x10);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)0xb0010000 + 0x104);
    uint32_t r3 = *(uint32_t *)(uintptr_t)r0;
    uint32_t r1;
    r2 <<= 1;
    do {
        r3 = r3 + r2;
        r3 &= 0x0fffffffu;
        r1 = r3 - r4;
        r1 <<= 4;
    } while ((r1 & 0x80000000u) != 0);
    *(uint32_t *)(uintptr_t)r0 = r3;
    return r0;
}

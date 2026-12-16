/*
 * fn_0824cff4 — S705 CM4 image, flash 0x0824cff4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0x13
 *   mov r3, r1
 *   beq .L824cffe_0824cff4
 *   cmp r0, #5
 *   bne .L824d008_0824cff4
 * .L824cffe_0824cff4:
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08302348
 * .L824d008_0824cff4:
 *   bx lr
 *   .word 0x060ab11c  @ pool +0x18
 *   .word 0x08330db0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824cff4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    if (a0 == 0x13 || a0 == 5) {
        return ext_08302348(0x08330db0, 0x060ab11c, 1, r3);
    }
    return a0;
}

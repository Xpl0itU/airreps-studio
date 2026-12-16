/*
 * fn_082f5444 — S705 CM4 image, flash 0x082f5444, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #1
 *   bl ext_08301d98
 *   ldr r3, [pc, #0x10]
 *   mov r2, r0
 *   str r0, [r3]
 *   cbnz r0, .L82f545e_082f5444
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #8]
 *   b.w ext_08235938
 * .L82f545e_082f5444:
 *   pop {r3, pc}
 *   .word 0x14246df4  @ pool +0x1c
 *   .word 0x06098cd3  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08235938(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301d98(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f5444(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08301d98(1, a1, a2, a3);
    uint32_t r3 = 0x14246df4;
    uint32_t r2 = r0;
    *(uint32_t *)(uintptr_t)0x14246df4 = r0;
    if (r0 != 0) {
        return r0;
    }
    uint32_t r1 = 0x06098cd3;
    return ext_08235938(r0, r1, r2, r3);
}

/*
 * fn_08212e4c — S705 CM4 image, flash 0x08212e4c, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   bl ext_08302348
 *   ldr r3, [pc, #0xc]
 *   movs r2, #0
 *   str r2, [r3]
 *   pop {r3, pc}
 *   .word 0x06076097  @ pool +0x14
 *   .word 0x0833122c  @ pool +0x18
 *   .word 0x142333a4  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08212e4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x06076097;
    uint32_t r0 = 0x0833122c;
    (void)a0;
    (void)a1;
    r0 = ext_08302348(r0, r1, 0, a3);
    uint32_t r3 = 0x142333a4;
    *(uint32_t *)(uintptr_t)r3 = 0;
    return r0;
}

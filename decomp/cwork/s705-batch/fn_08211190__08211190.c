/*
 * fn_08211190 — S705 CM4 image, flash 0x08211190, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08302348
 *   pop.w {r3, lr}
 *   movs r0, #1
 *   b.w ext_08211138
 *   .word 0x0833122c  @ pool +0x18
 *   .word 0x060755c9  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08211138(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08211190(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3 = a3;
    r0 = 0x0833122c;
    r1 = 0x060755c9;
    r2 = 0;
    (void)ext_08302348(r0, r1, r2, r3);
    r0 = 1;
    return ext_08211138(r0, r1, r2, r3);
}

/*
 * fn_08202d18 — S705 CM4 image, flash 0x08202d18, 22 bytes.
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
 *   movs r0, #2
 *   b.w ext_081fa654
 *   .word 0x083309f8  @ pool +0x18
 *   .word 0x06062642  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08202d18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = 0x083309f8;
    r1 = 0x06062642;
    r2 = 0;
    r0 = ext_08302348(r0, r1, r2, r3);
    r0 = 2;
    return ext_081fa654(r0, r1, r2, r3);
}

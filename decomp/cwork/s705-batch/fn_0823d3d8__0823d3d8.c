/*
 * fn_0823d3d8 — S705 CM4 image, flash 0x0823d3d8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_08302348
 *   bl ext_081d0ecc
 *   bl ext_0823d378
 *   pop.w {r3, lr}
 *   b.w ext_0823d334
 *   .word 0x0609e5e7  @ pool +0x1c
 *   .word 0x083310c0  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0ecc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823d334(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823d378(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823d3d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    r1 = 0x0609e5e7;
    r0 = 0x083310c0;
    r2 = 0;
    r0 = ext_08302348(r0, r1, r2, a3);
    r0 = ext_081d0ecc(r0, r1, r2, a3);
    r0 = ext_0823d378(r0, r1, r2, a3);
    return ext_0823d334(r0, r1, r2, a3);
}

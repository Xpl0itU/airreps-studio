/*
 * fn_08201158 — S705 CM4 image, flash 0x08201158, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x1c]
 *   ldr r0, [pc, #0x1c]
 *   movs r2, #0
 *   bl ext_08302348
 *   bl ext_081fca84
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0x60
 *   movs r1, #0
 *   b.w ext_08262838
 *   .word 0x06061238  @ pool +0x20
 *   .word 0x083309f8  @ pool +0x24
 *   .word 0x142322f4  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fca84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08201158(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = 0x06061238;
    r0 = 0x083309f8;
    r2 = 0;
    r0 = ext_08302348(r0, r1, r2, r3);
    r0 = ext_081fca84(r0, r1, r2, r3);
    r0 = 0x142322f4;
    r2 = 0x60;
    r1 = 0;
    return ext_08262838(r0, r1, r2, r3);
}

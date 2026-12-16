/*
 * fn_081fde34 — S705 CM4 image, flash 0x081fde34, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r1, [pc, #0x14]
 *   mov r4, r0
 *   movs r2, #0
 *   ldr r0, [pc, #0x10]
 *   bl ext_08302348
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_081fdd00
 *   .word 0x0605df7f  @ pool +0x18
 *   .word 0x083309f8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdd00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fde34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r1 = 0x0605df7f;
    r4 = r0;
    r2 = 0;
    r0 = 0x083309f8;
    r0 = ext_08302348(r0, r1, r2, r3);
    r0 = r4;
    return ext_081fdd00(r0, r1, r2, r3);
}

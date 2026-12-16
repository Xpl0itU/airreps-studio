/*
 * fn_08203ed0 — S705 CM4 image, flash 0x08203ed0, 26 bytes.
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
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   movs r2, #8
 *   movs r1, #0xff
 *   b.w ext_0820c1dc
 *   .word 0x0606383d  @ pool +0x1c
 *   .word 0x08330a14  @ pool +0x20
 *   .word 0x1423289c  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08203ed0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08302348(0x08330a14, 0x0606383d, 0, a3);
    return ext_0820c1dc(0x1423289c, 0xff, 8, a3);
}

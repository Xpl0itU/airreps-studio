/*
 * fn_0828ba6c — S605 CM4 image, flash 0x0828BA6C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0828d580
 *   movs r0, #0xff
 *   bl ext_0828c6c0
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   movs r2, #8
 *   movs r1, #0
 *   b.w ext_08264998
 *   .word 0x142413f4  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c6c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d580(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828ba6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_0828d580(a0, a1, a2, a3);
    ext_0828c6c0(0xff, a1, a2, a3);
    return ext_08264998(0x142413f4, 0, 8, a3);
}

/*
 * fn_0828d9c0 — S705 CM4 image, flash 0x0828d9c0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   bl ext_08278b3c
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   b.w ext_08278b3c
 *   .word 0x08325f14  @ pool +0x14
 *   .word 0x08325ef8  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08278b3c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828d9c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x08325f14;
    (void)a0;
    r0 = ext_08278b3c(r0, a1, a2, a3);
    (void)r0;
    r0 = 0x08325ef8;
    return ext_08278b3c(r0, a1, a2, a3);
}

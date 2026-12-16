/*
 * fn_08235c08 — S705 CM4 image, flash 0x08235c08, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   bl ext_08302348
 *   pop.w {r3, lr}
 *   b.w ext_08226c38
 *   .word 0x0609915d  @ pool +0x14
 *   .word 0x08330d5c  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08226c38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08235c08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0609915d;
    uint32_t r0 = 0x08330d5c;
    uint32_t r2 = 0;
    r0 = ext_08302348(r0, r1, r2, a3);
    return ext_08226c38(r0, r1, r2, a3);
}

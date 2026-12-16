/*
 * fn_0825b2cc — S705 CM4 image, flash 0x0825b2cc, 28 bytes.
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
 *   movs r0, #1
 *   bl ext_08259be8
 *   pop.w {r3, lr}
 *   movs r0, #0
 *   b.w ext_0825b184
 *   .word 0x060b9bb0  @ pool +0x1c
 *   .word 0x08330db0  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08259be8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b2cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08302348(0x08330db0, 0x060b9bb0, 0, a3);
    (void)ext_08259be8(1, 0x060b9bb0, 0, a3);
    return ext_0825b184(0, 0x060b9bb0, 0, a3);
}

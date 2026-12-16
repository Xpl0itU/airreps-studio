/*
 * fn_0828990c — S705 CM4 image, flash 0x0828990c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0828b420
 *   movs r0, #0xff
 *   bl ext_0828a560
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   movs r2, #8
 *   movs r1, #0
 *   b.w ext_08262838
 *   .word 0x14241414  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828a560(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b420(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828990c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0828b420(a0, a1, a2, a3);
    (void)ext_0828a560(0xff, a1, a2, a3);
    return ext_08262838(0x14241414, 0, 8, a3);
}

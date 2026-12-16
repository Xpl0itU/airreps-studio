/*
 * fn_0824f02c — S705 CM4 image, flash 0x0824f02c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r2, [pc, #0x14]
 *   mov.w r1, #0x210
 *   movs r0, #0
 *   bl ext_081fd420
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   b.w ext_0821fe94
 *   .word 0x0824ea8d  @ pool +0x18
 *   .word 0x0824ea29  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821fe94(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824f02c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081fd420(0, 0x210, 0x0824ea8d, a3);
    return ext_0821fe94(0x0824ea29, 0x210, 0x0824ea8d, a3);
}

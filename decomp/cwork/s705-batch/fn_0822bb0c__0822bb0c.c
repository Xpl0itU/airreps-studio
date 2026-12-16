/*
 * fn_0822bb0c — S705 CM4 image, flash 0x0822bb0c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [r3]
 *   bl ext_0822ad80
 *   rsb.w r0, r0, #0xf
 *   uxth r0, r0
 *   pop {r3, pc}
 *   .word 0x14235744  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822ad80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822bb0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14235744;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r3;
    r0 = ext_0822ad80(r0, a1, a2, a3);
    r0 = 0xf - r0;
    r0 = r0 & 0xffff;
    return r0;
}

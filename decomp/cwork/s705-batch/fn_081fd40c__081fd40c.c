/*
 * fn_081fd40c — S705 CM4 image, flash 0x081fd40c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   ldr r4, [pc, #0xc]
 *   ldr.w r0, [r4, r0, lsl #2]
 *   ldr.w r4, [sp], #4
 *   b.w ext_08301148
 *   .word 0x040243c0  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd40c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x040243c0u;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + (a0 << 2));
    return ext_08301148(r0, a1, a2, a3);
}

/*
 * fn_081fd102 — S705 CM4 image, flash 0x081fd102, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   ldrb.w r4, [sp, #4]
 *   str r4, [sp, #4]
 *   uxth r2, r2
 *   ldr.w r4, [sp], #4
 *   b.w ext_083021c8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083021c8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd102(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2 & 0xffff;
    return ext_083021c8(a0, a1, r2, a3);
}

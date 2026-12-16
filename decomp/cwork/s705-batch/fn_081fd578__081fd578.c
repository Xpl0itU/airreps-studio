/*
 * fn_081fd578 — S705 CM4 image, flash 0x081fd578, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, #1
 *   ldr r3, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldrb.w r3, [r3, r0, lsl #3]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   b.w ext_08302348
 *   .word 0x1423219c  @ pool +0x14
 *   .word 0x0605da57  @ pool +0x18
 *   .word 0x083309dc  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd578(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - 1;
    uint32_t r3 = 0x1423219cu;
    uint32_t r1 = 0x0605da57u;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + (r0 << 3));
    r0 = 0x083309dcu;
    return ext_08302348(r0, r1, 1, r3);
}

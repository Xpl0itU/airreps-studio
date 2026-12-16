/*
 * fn_08294d28 — S705 CM4 image, flash 0x08294d28, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08302488
 *   ldr r3, [pc, #0xc]
 *   ubfx.w r0, r0, #0, #0x16
 *   orr.w r0, r0, #0x400000
 *   str r0, [r3]
 *   pop {r3, pc}
 *   .word 0x14241560  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302488(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294d28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08302488(a0, a1, a2, a3);
    r0 = r0 & 0x3FFFFF;
    r0 = r0 | 0x400000;
    *(uint32_t *)(uintptr_t)0x14241560 = r0;
    return r0;
}

/*
 * fn_081db9d8 — S705 CM4 image, flash 0x081DB9D8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   ldr r3, [r3, #4]
 *   adds r0, #8
 *   lsr.w r0, r3, r0
 *   and.w r0, r0, #1
 *   bx lr
 *   .word 0x14206d88  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db9d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    a0 = a0 + 8;
    return (r3 >> a0) & 1;
}

/*
 * fn_082425cc — S705 CM4 image, flash 0x082425cc, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldrb.w r0, [r3, r0, lsl #1]
 *   bx lr
 *   .word 0x142077da  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082425cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint8_t *)((uint8_t *)(uintptr_t)0x142077da + (a0 << 1));
}

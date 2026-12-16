/*
 * fn_081fe0d0 — S705 CM4 image, flash 0x081fe0d0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldrb r0, [r3]
 *   ubfx.w r0, r0, #6, #1
 *   bx lr
 *   .word 0x14232278  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fe0d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0x14232278;
    r0 = *(uint8_t *)(uintptr_t)r3;
    r0 = (r0 >> 6) & 1u;
    return r0;
}

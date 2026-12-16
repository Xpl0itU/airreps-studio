/*
 * fn_082a9f54 — S705 CM4 image, flash 0x082a9f54, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   mov.w r2, #0x1b4
 *   mla.w r1, r2, r1, r3
 *   ldrh.w r3, [r1, #0x71c]
 *   subs r3, r3, r0
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .word 0x04025b98  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082a9f54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04025b98;
    uint32_t r2 = 0x1b4;
    uint32_t r1 = r2 * a1 + r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 0x71c);
    r3 = r3 - a0;
    uint32_t r0 = 0 - r3;
    r0 = r0 + r3 + (r3 == 0 ? 1u : 0u);
    return r0;
}

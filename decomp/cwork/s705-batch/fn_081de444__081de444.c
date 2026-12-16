/*
 * fn_081de444 — S705 CM4 image, flash 0x081DE444, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [r3, #0x74]
 *   and.w r0, r0, #0x600
 *   sub.w r3, r0, #0x600
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .word 0xa2080000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081de444(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)0xa2080000 + 0x74);
    r0 &= 0x600;
    uint32_t r3 = r0 - 0x600;
    r0 = 0 - r3;
    uint32_t c = (r3 == 0) ? 1u : 0u;
    r0 = r0 + r3 + c;
    return r0;
}

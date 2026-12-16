/*
 * fn_0833ae78 — S705 CM4 image, flash 0x0833ae78, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3, #4]
 *   ubfx.w r0, r0, #0, #9
 *   subs r0, #0x10
 *   bx lr
 *   .word 0xe000ed00  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ae78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xe000ed00;
    uint32_t r0 = *(uint32_t *)(uintptr_t)(r3 + 4);
    r0 = r0 & 0x1ff;
    r0 = r0 - 0x10;
    return r0;
}

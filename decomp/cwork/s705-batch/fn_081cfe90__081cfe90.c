/*
 * fn_081cfe90 — S705 CM4 image, flash 0x081cfe90, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   cbnz r0, .L81cfe9c_081cfe90
 *   ldr r0, [r3, #0x20]
 *   .L81cfe96_081cfe90:
 *   and.w r0, r0, #1
 *   bx lr
 *   .L81cfe9c_081cfe90:
 *   ldr r0, [r3, #0x50]
 *   b .L81cfe96_081cfe90
 *   .word 0xa2090000  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cfe90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa2090000u;
    uint32_t r0;
    if (a0 != 0) {
        goto L81cfe9c_081cfe90;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x20);
L81cfe96_081cfe90:
    r0 = r0 & 1u;
    return r0;
L81cfe9c_081cfe90:
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50);
    goto L81cfe96_081cfe90;
}

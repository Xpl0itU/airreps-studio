/*
 * fn_0833b1c0 — S705 CM4 image, flash 0x0833b1c0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   lsrs r3, r0, #5
 *   movs r2, #1
 *   and.w r0, r0, #0x1f
 *   lsl.w r0, r2, r0
 *   ldr r2, [pc, #8]
 *   adds r3, #6
 *   ldr r2, [r2]
 *   str.w r0, [r2, r3, lsl #2]
 *   bx lr
 *   .word 0x040243cc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833b1c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 >> 5;
    uint32_t r2 = 1;
    uint32_t r0 = a0 & 0x1f;
    r0 = r2 << r0;
    r2 = 0x040243cc;
    r3 = r3 + 6;
    r2 = *(uint32_t *)(uintptr_t)r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + (r3 << 2)) = r0;
    return r0;
}

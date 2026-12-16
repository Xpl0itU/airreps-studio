/*
 * fn_0833b2d8 — S705 CM4 image, flash 0x0833b2d8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r2, .L833b2e2_0833b2d8
 *   subs r0, r1, r0
 *   str r0, [r2]
 *   movs r0, #0
 *   bx lr
 * .L833b2e2_0833b2d8:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833b2d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 0) {
        return 0xffffffff;
    }
    uint32_t r0 = a1 - a0;
    *(uint32_t *)(uintptr_t)a2 = r0;
    return 0;
}

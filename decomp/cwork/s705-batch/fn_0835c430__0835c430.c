/*
 * fn_0835c430 — S705 CM4 image, flash 0x0835c430, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L835c43e_0835c430
 *   cmp r1, #4
 *   itt eq
 *   ldreq r3, [pc, #4]
 *   streq.w r3, [r0, #0xb4]
 *   .L835c43e_0835c430:
 *   bx lr
 *   .word 0x04021ae5  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835c430(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 1 && a1 == 4) {
        uint32_t r3 = 0x04021ae5;
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xb4) = r3;
    }
    return a0;
}

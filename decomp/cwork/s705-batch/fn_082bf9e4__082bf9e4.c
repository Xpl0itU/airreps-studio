/*
 * fn_082bf9e4 — S705 CM4 image, flash 0x082bf9e4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 *   .L82bf9e8_082bf9e4:
 *   cmp r2, r1
 *   bne .L82bf9ee_082bf9e4
 *   bx lr
 *   .L82bf9ee_082bf9e4:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L82bf9e8_082bf9e4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082bf9e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2 + a1;
    uint32_t r3;
    r0 = r0 - 1;
L82bf9e8_082bf9e4:
    if (r2 == r1) {
        return r0;
    }
    r2 = r2 - 1;
    r3 = *(uint8_t *)(uintptr_t)r2;
    r0 = r0 + 1;
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    goto L82bf9e8_082bf9e4;
}

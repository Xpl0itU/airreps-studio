/*
 * fn_082d2f80 — S865 CM4 image, flash 0x082d2f80, 26 bytes.
 * Module: bt/dm2l/dm2l_core [bt/dm2l/dm2l_core]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r1, #4]
 * .L82d2f82_082d2f80:
 *   cmp r1, r3
 *   beq .L82d2f96_082d2f80
 *   ldr r2, [r3, #0x1c]
 *   cmp r2, r0
 *   bne .L82d2f92_082d2f80
 *   add.w r0, r3, #8
 *   bx lr
 * .L82d2f92_082d2f80:
 *   ldr r3, [r3, #4]
 *   b .L82d2f82_082d2f80
 * .L82d2f96_082d2f80:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d2f80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t r0 = a0;
    uint32_t r2;

L82d2f82_082d2f80:
    if (a1 == r3) {
        goto L82d2f96_082d2f80;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1c);
    if (r2 == r0) {
        return r3 + 8;
    }

L82d2f92_082d2f80:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    goto L82d2f82_082d2f80;

L82d2f96_082d2f80:
    return 0;
}

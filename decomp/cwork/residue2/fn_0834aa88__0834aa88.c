/*
 * fn_0834aa88 — S865 CM4 image, flash 0x0834aa88, 20 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   lsls r3, r1, #1
 *   subs r2, r2, r0
 * .L834aa8c_0834aa88:
 *   tst.w r2, #0x8000000
 *   bne .L834aa96_0834aa88
 *   subs r2, r2, r3
 *   cbnz r1, .L834aa98_0834aa88
 * .L834aa96_0834aa88:
 *   bx lr
 * .L834aa98_0834aa88:
 *   add r0, r3
 *   b .L834aa8c_0834aa88
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834aa88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 << 1;
    uint32_t r2 = a2 - a0;
    uint32_t r0 = a0;

L834aa8c_0834aa88:
    if ((r2 & 0x08000000u) != 0) {
        goto L834aa96_0834aa88;
    }
    r2 = r2 - r3;
    if (a1 != 0) {
        goto L834aa98_0834aa88;
    }

L834aa96_0834aa88:
    return r0;

L834aa98_0834aa88:
    r0 = r0 + r3;
    goto L834aa8c_0834aa88;
}

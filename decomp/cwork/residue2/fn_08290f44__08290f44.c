/*
 * fn_08290f44 — S865 CM4 image, flash 0x08290f44, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8290f50_08290f44
 *   subs r3, r0, #1
 *   tst r3, r0
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 * .L8290f50_08290f44:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08290f44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;

    if (r0 == 0) {
        goto L8290f50_08290f44;
    }
    r3 = r0 - 1;
    if ((r3 & r0) == 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }

L8290f50_08290f44:
    return r0;
}

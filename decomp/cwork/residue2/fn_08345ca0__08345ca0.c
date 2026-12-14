/*
 * fn_08345ca0 — S865 CM4 image, flash 0x08345ca0, 26 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #0xa
 * .L8345ca4_08345ca0:
 *   cmp r0, #9
 *   bhi .L8345cb2_08345ca0
 *   cbz r0, .L8345cac_08345ca0
 *   adds r3, #1
 * .L8345cac_08345ca0:
 *   add.w r0, r3, #0x1d
 *   bx lr
 * .L8345cb2_08345ca0:
 *   adds r3, #1
 *   udiv.w r0, r0, r2
 *   b .L8345ca4_08345ca0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08345ca0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = 0xa;
    uint32_t r0 = a0;

L8345ca4_08345ca0:
    if (r0 > 9) {
        goto L8345cb2_08345ca0;
    }
    if (r0 != 0) {
        r3 = r3 + 1;
    }

L8345cac_08345ca0:
    return r3 + 0x1d;

L8345cb2_08345ca0:
    r3 = r3 + 1;
    r0 = r0 / r2; /* udiv.w r0, r0, r2 */
    goto L8345ca4_08345ca0;
}

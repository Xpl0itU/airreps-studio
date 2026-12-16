/*
 * fn_0833ddd8 — S705 CM4 image, flash 0x0833ddd8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #0xa
 * .L833dddc_0833ddd8:
 *   cmp r0, #9
 *   bhi .L833ddea_0833ddd8
 *   cbz r0, .L833dde4_0833ddd8
 *   adds r3, #1
 * .L833dde4_0833ddd8:
 *   add.w r0, r3, #0x1d
 *   bx lr
 * .L833ddea_0833ddd8:
 *   adds r3, #1
 *   udiv.w r0, r0, r2
 *   b .L833dddc_0833ddd8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ddd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = 0xa;
    uint32_t r3 = 0;
L833dddc_0833ddd8:
    if (r0 > 9) {
        r3 += 1;
        r0 = r0 / r2;
        goto L833dddc_0833ddd8;
    }
    if (r0 != 0) {
        r3 += 1;
    }
    return r3 + 0x1d;
}

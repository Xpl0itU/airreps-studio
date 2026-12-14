/*
 * fn_082e5fd8 — S865 CM4 image, flash 0x082e5fd8, 14 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L82e5fe4_082e5fd8
 *   ldrb r0, [r1, #5]
 *   lsrs r0, r0, #6
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 * .L82e5fe4_082e5fd8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e5fd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    uint32_t c;

    if (r0 == 0) {
        goto L82e5fe4_082e5fd8;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 5);
    r0 = r0 >> 6;
    r3 = r0 - 1;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;

L82e5fe4_082e5fd8:
    return r0;
}

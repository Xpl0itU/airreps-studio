/*
 * fn_082d259e — S865 CM4 image, flash 0x082d259e, 24 bytes.
 * Module: bt/dm2l/dm2l_core [bt/dm2l/dm2l_core]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   add r0, r3
 *   ldrb.w r3, [r0, #-0x8]
 *   cbnz r3, .L82d25b2_082d259e
 *   ldrh r3, [r0]
 *   subs r3, r3, r1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 * .L82d25b2_082d259e:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d259e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r0 = a0 + r3;
    uint32_t c;

    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 - 8);
    if (r3 != 0) {
        goto L82d25b2_082d259e;
    }
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0);
    r3 = r3 - a1;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;
    return r0;

L82d25b2_082d259e:
    return 0;
}

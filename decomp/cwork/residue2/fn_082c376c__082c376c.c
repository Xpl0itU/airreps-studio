/*
 * fn_082c376c — S865 CM4 image, flash 0x082c376c, 20 bytes.
 * Module: bt/dm2l/lm [bt/dm2l/lm]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 * .L82c3770_082c376c:
 *   cmp r2, r1
 *   bne .L82c3776_082c376c
 *   bx lr
 * .L82c3776_082c376c:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L82c3770_082c376c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c376c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2 + a1;
    uint32_t r0 = a0 - 1;
    uint32_t r3;

L82c3770_082c376c:
    if (r2 != a1) {
        goto L82c3776_082c376c;
    }
    return r0;

L82c3776_082c376c:
    r2 = r2 - 1; /* ldrb.w r3, [r2, #-0x1]! */
    r3 = *(uint8_t *)(uintptr_t)r2;
    r0 = r0 + 1; /* strb.w r3, [r0, #1]! */
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    goto L82c3770_082c376c;
}

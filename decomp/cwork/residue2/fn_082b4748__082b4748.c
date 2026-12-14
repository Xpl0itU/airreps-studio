/*
 * fn_082b4748 — S865 CM4 image, flash 0x082b4748, 20 bytes.
 * Module: bt/dm2l/ll [bt/dm2l/ll]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 * .L82b474c_082b4748:
 *   cmp r2, r1
 *   bne .L82b4752_082b4748
 *   bx lr
 * .L82b4752_082b4748:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L82b474c_082b4748
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b4748(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2 + a1;
    uint32_t r0 = a0 - 1;
    uint32_t r3;

L82b474c_082b4748:
    if (r2 != a1) {
        goto L82b4752_082b4748;
    }
    return r0;

L82b4752_082b4748:
    r2 = r2 - 1; /* ldrb.w r3, [r2, #-0x1]! */
    r3 = *(uint8_t *)(uintptr_t)r2;
    r0 = r0 + 1; /* strb.w r3, [r0, #1]! */
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    goto L82b474c_082b4748;
}

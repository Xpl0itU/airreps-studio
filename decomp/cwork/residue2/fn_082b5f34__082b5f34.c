/*
 * fn_082b5f34 — S865 CM4 image, flash 0x082b5f34, 26 bytes.
 * Module: bt/dm2l/ll [bt/dm2l/ll]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrb.w r4, [sp, #8]
 *   muls r2, r4, r2
 *   movw.w r4, #0x4e2
 *   muls r2, r4, r2
 *   cbnz r3, .L82b5f4a_082b5f34
 *   subs r0, r1, r0
 * .L82b5f46_082b5f34:
 *   add r0, r2
 *   pop {r4, pc}
 * .L82b5f4a_082b5f34:
 *   add r0, r1
 *   b .L82b5f46_082b5f34
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b5f34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0; /* ldrb.w r4, [sp, #8] — incoming stack argument, not in the signature */
    uint32_t r2;
    uint32_t r0;

    r2 = r4 * a2; /* muls r2, r4, r2 */
    r4 = 0x4e2;
    r2 = r4 * r2; /* muls r2, r4, r2 */
    if (a3 != 0) {
        goto L82b5f4a_082b5f34;
    }
    r0 = a1 - a0;

L82b5f46_082b5f34:
    r0 = r0 + r2;
    return r0;

L82b5f4a_082b5f34:
    r0 = a0 + a1;
    goto L82b5f46_082b5f34;
}

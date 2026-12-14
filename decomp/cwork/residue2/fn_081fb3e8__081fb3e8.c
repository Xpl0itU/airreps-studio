/*
 * fn_081fb3e8 — S865 CM4 image, flash 0x081fb3e8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   add.w r1, r0, r1, lsl #2
 *   movs r3, #0
 * .L81fb3ee_081fb3e8:
 *   cmp r0, r1
 *   blo .L81fb3f4_081fb3e8
 *   bx lr
 * .L81fb3f4_081fb3e8:
 *   ldr.w r2, [r1, #-0x4]!
 *   orr.w r3, r3, r2, lsr #1
 *   str r3, [r1]
 *   lsls r3, r2, #0x1f
 *   b .L81fb3ee_081fb3e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb3e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0 + (a1 << 2);
    uint32_t r3 = 0;
    uint32_t r0 = a0;
    uint32_t r2;

L81fb3ee_081fb3e8:
    if (r0 < r1) {
        goto L81fb3f4_081fb3e8;
    }
    return r0;

L81fb3f4_081fb3e8:
    r1 = r1 - 4; /* ldr.w r2, [r1, #-0x4]! */
    r2 = *(uint32_t *)(uintptr_t)r1;
    r3 = r3 | (r2 >> 1); /* orr.w r3, r3, r2, lsr #1 */
    *(uint32_t *)(uintptr_t)r1 = r3;
    r3 = r2 << 0x1f;
    goto L81fb3ee_081fb3e8;
}

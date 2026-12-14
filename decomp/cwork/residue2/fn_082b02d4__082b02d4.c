/*
 * fn_082b02d4 — S865 CM4 image, flash 0x082b02d4, 28 bytes.
 * Module: bt/dm2l/ll [bt/dm2l/ll]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #0x54
 * .L82b02d8_082b02d4:
 *   cmp r3, #5
 *   bne .L82b02e0_082b02d4
 *   movs r0, #0
 *   bx lr
 * .L82b02e0_082b02d4:
 *   mul.w r1, r2, r3
 *   adds r3, #1
 *   ldrb r1, [r0, r1]
 *   lsls r1, r1, #0x1e
 *   bpl .L82b02d8_082b02d4
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b02d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = 0x54;
    uint32_t r0 = a0;
    uint32_t r1;

L82b02d8_082b02d4:
    if (r3 != 5) {
        goto L82b02e0_082b02d4;
    }
    return 0;

L82b02e0_082b02d4:
    r1 = r2 * r3; /* mul.w r1, r2, r3 */
    r3 = r3 + 1;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r1);
    r1 = r1 << 0x1e;
    if ((int32_t)r1 >= 0) {
        goto L82b02d8_082b02d4;
    }
    return 1;
}

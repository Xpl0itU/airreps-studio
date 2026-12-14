/*
 * fn_082454c8 — S865 CM4 image, flash 0x082454c8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L82454d4_082454c8
 *   add r1, r0
 *   mov r3, r0
 *   movs r2, #0
 * .L82454d0_082454c8:
 *   cmp r3, r1
 *   bne .L82454d6_082454c8
 * .L82454d4_082454c8:
 *   bx lr
 * .L82454d6_082454c8:
 *   strb.w r2, [r3], #1
 *   b .L82454d0_082454c8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082454c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;

    if (a0 == 0) {
        goto L82454d4_082454c8;
    }
    r1 = a1 + a0;
    r3 = a0;
    r2 = 0;

L82454d0_082454c8:
    if (r3 != r1) {
        goto L82454d6_082454c8;
    }

L82454d4_082454c8:
    return a0;

L82454d6_082454c8:
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2; /* strb.w r2, [r3], #1 */
    r3 = r3 + 1;
    goto L82454d0_082454c8;
}

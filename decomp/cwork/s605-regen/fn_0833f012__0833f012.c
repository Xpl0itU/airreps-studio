/*
 * fn_0833f012 — S605 CM4 image, flash 0x0833F012, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [r0, #0x18]
 *   movs r3, #0
 * .L833f016_0833f012:
 *   cmp r3, r1
 *   bls .L833f01c_0833f012
 *   bx lr
 * .L833f01c_0833f012:
 *   ldr r3, [r0, #0x18]
 *   subs r3, r3, r2
 *   b .L833f016_0833f012
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833f012(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    uint32_t r3;

    (void)a2;
    (void)a3;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18);
    r3 = 0;
L833f016_0833f012:
    if (r3 > a1)
        return a0;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18) - r2;
    goto L833f016_0833f012;
}

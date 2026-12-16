/*
 * fn_0833b3c6 — S705 CM4 image, flash 0x0833b3c6, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [r0, #0x18]
 *   movs r3, #0
 * .L833b3ca_0833b3c6:
 *   cmp r3, r1
 *   bls .L833b3d0_0833b3c6
 *   bx lr
 * .L833b3d0_0833b3c6:
 *   ldr r3, [r0, #0x18]
 *   subs r3, r3, r2
 *   b .L833b3ca_0833b3c6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833b3c6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18);
    uint32_t r3 = 0;
L833b3ca_0833b3c6:
    if (r3 <= a1) {
        goto L833b3d0_0833b3c6;
    }
    return a0;
L833b3d0_0833b3c6:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18);
    r3 = r3 - r2;
    goto L833b3ca_0833b3c6;
}

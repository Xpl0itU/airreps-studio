/*
 * fn_08342bc0 — S705 CM4 image, flash 0x08342bc0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   lsls r3, r1, #1
 *   subs r2, r2, r0
 *   .L8342bc4_08342bc0:
 *   tst.w r2, #0x8000000
 *   bne .L8342bce_08342bc0
 *   subs r2, r2, r3
 *   cbnz r1, .L8342bd0_08342bc0
 *   .L8342bce_08342bc0:
 *   bx lr
 *   .L8342bd0_08342bc0:
 *   add r0, r3
 *   b .L8342bc4_08342bc0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08342bc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = a1 << 1;
    uint32_t r2 = a2 - r0;

L8342bc4_08342bc0:
    if (r2 & 0x08000000u)
        return r0;
    r2 -= r3;
    if (a1 == 0)
        return r0;
    r0 += r3;
    goto L8342bc4_08342bc0;
}

/*
 * fn_082d1848 — S705 CM4 image, flash 0x082d1848, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   eors r1, r0
 *   and.w r1, r1, #0x1f
 *   movs r0, #0
 * .L82d1850_082d1848:
 *   cbnz r1, .L82d1854_082d1848
 *   bx lr
 * .L82d1854_082d1848:
 *   and.w r3, r1, #1
 *   add r0, r3
 *   uxtb r0, r0
 *   lsrs r1, r1, #1
 *   b .L82d1850_082d1848
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d1848(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = (a1 ^ a0) & 0x1f;
    uint32_t r0 = 0;
    uint32_t r3;
L82d1850_082d1848:
    if (r1 == 0) {
        return r0;
    }
    r3 = r1 & 1;
    r0 = r0 + r3;
    r0 = (uint8_t)r0;
    r1 = r1 >> 1;
    goto L82d1850_082d1848;
}

/*
 * fn_0820c1c6 — S705 CM4 image, flash 0x0820c1c6, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   mov r3, r0
 *   cbz r0, .L820c1d6_0820c1c6
 *   cbz r1, .L820c1d6_0820c1c6
 *   cbz r2, .L820c1d6_0820c1c6
 *   pop {r4, r5}
 *   b.w ext_08301508
 * .L820c1d6_0820c1c6:
 *   mov r0, r3
 *   pop {r4, r5}
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c1c6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    if (a0 != 0 && a1 != 0 && a2 != 0)
        return ext_08301508(a0, a1, a2, r3);
    return r3;
}

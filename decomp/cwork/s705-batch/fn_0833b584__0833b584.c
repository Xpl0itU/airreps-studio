/*
 * fn_0833b584 — S705 CM4 image, flash 0x0833b584, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0x3f
 *   bhi .L833b590_0833b584
 *   cmp r0, #1
 *   beq .L833b590_0833b584
 *   b.w ext_0833b4b4
 * .L833b590_0833b584:
 *   mvn.w r0, #2
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833b4b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833b584(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 0x3f) {
        goto L833b590_0833b584;
    }
    if (a0 == 1) {
        goto L833b590_0833b584;
    }
    return ext_0833b4b4(a0, a1, a2, a3);
L833b590_0833b584:
    return 0xfffffffd;
}

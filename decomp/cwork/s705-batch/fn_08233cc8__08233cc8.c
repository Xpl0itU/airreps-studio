/*
 * fn_08233cc8 — S705 CM4 image, flash 0x08233cc8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp.w r3, r1, lsl #1
 *   blo .L8233cd2_08233cc8
 *   b.w ext_082335c8
 * .L8233cd2_08233cc8:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082335c8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08233cc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a3 < (a1 << 1))
        goto L8233cd2_08233cc8;
    return ext_082335c8(a0, a1, a2, a3);
L8233cd2_08233cc8:
    return 0xffffffffu;
}

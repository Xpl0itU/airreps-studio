/*
 * fn_08202e44 — S705 CM4 image, flash 0x08202e44, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0xd
 *   bne .L8202e4c_08202e44
 *   b.w ext_08202e04
 * .L8202e4c_08202e44:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08202e04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08202e44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0xd)
        goto L8202e4c_08202e44;
    return ext_08202e04(a0, a1, a2, a3);
L8202e4c_08202e44:
    return a0;
}

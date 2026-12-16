/*
 * fn_08241794 — S705 CM4 image, flash 0x08241794, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   bne .L824179e_08241794
 *   movs r0, #0
 *   b.w ext_08241770
 * .L824179e_08241794:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08241770(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241794(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 1) {
        return ext_08241770(0, a1, a2, a3);
    }
L824179e_08241794:
    return a0;
}

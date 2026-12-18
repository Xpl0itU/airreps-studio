/*
 * fn_081d0bd8 — S605 CM4 image, flash 0x081D0BD8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   bne .L81d0be0_081d0bd8
 *   b.w ext_081d08b4
 * .L81d0be0_081d0bd8:
 *   b.w ext_081d0b48
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_081d08b4(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_081d0b48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d0bd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 2u)
        goto L81d0be0_081d0bd8;
    ext_081d08b4(a0, a1, a2, a3);
L81d0be0_081d0bd8:
    return ext_081d0b48(a0, a1, a2, a3);
}

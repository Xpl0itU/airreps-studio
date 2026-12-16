/*
 * fn_08233f24 — S705 CM4 image, flash 0x08233f24, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r1, #1
 *   push {r3, lr}
 *   bne .L8233f2e_08233f24
 *   bl ext_08293a88
 * .L8233f2e_08233f24:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08293a88(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08233f24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 != 1)
        goto L8233f2e_08233f24;
    a0 = ext_08293a88(a0, a1, a2, a3);
L8233f2e_08233f24:
    return a0;
}

/*
 * fn_081e4800 — S865 CM4 image, flash 0x081e4800, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r0, .L81e4806_081e4800
 *   mov r0, r1
 *   bx lr
 * .L81e4806_081e4800:
 *   cmp r0, #1
 *   bne .L81e480e_081e4800
 *   adds r0, r1, #4
 *   bx lr
 * .L81e480e_081e4800:
 *   cmp r0, #2
 *   ite eq
 *   addeq.w r0, r1, #9
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e4800(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if (r0 == 0) {
        r0 = a1;
        return r0;
    }

L81e4806_081e4800:
    if (r0 != 1) {
        goto L81e480e_081e4800;
    }
    return a1 + 4;

L81e480e_081e4800:
    if (r0 == 2) {
        r0 = a1 + 9;
    } else {
        r0 = 0;
    }
    return r0;
}

/*
 * fn_081e47f8 — S705 CM4 image, flash 0x081e47f8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r0, .L81e47fe_081e47f8
 *   mov r0, r1
 *   bx lr
 *   .L81e47fe_081e47f8:
 *   cmp r0, #1
 *   bne .L81e4806_081e47f8
 *   adds r0, r1, #4
 *   bx lr
 *   .L81e4806_081e47f8:
 *   cmp r0, #2
 *   ite eq
 *   addeq.w r0, r1, #9
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e47f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a1;
    }
    if (a0 == 1) {
        return a1 + 4u;
    }
    if (a0 == 2) {
        return a1 + 9u;
    }
    return 0;
}

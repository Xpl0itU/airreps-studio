/*
 * fn_081eb0f4 — S705 CM4 image, flash 0x081eb0f4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r2, #2
 *   bne .L81eb102_081eb0f4
 *   cmp r1, #0x40
 *   bne .L81eb102_081eb0f4
 *   cbnz r3, .L81eb102_081eb0f4
 *   b.w ext_081eaea0
 * .L81eb102_081eb0f4:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081eaea0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081eb0f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 2 && a1 == 0x40 && a3 == 0) {
        return ext_081eaea0(a0, a1, a2, a3);
    }
    return a0;
}

/*
 * fn_081e4820 — S605 CM4 image, flash 0x081E4820, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   bhi .L81e482a_081e4820
 *   uxtb r0, r0
 *   b.w ext_081cb878
 * .L81e482a_081e4820:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_081cb878(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e4820(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((uint32_t)a0 > 2u) {
        goto L81e482a_081e4820;
    }
    a0 = (uint8_t)a0;
    return ext_081cb878(a0, a1, a2, a3);
L81e482a_081e4820:
    return a0;
}

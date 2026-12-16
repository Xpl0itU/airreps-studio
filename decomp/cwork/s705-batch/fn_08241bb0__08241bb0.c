/*
 * fn_08241bb0 — S705 CM4 image, flash 0x08241bb0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r0, .L8241bb6_08241bb0
 *   b.w ext_082418a0
 * .L8241bb6_08241bb0:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082418a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241bb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return 1;
    }
    return ext_082418a0(a0, a1, a2, a3);
}

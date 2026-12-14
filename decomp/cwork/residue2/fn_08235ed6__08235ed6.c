/*
 * fn_08235ed6 — S865 CM4 image, flash 0x08235ed6, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0
 *   ite eq
 *   mvneq.w r0, #0x1b00
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235ed6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    if (a0 == 0) {
        r0 = ~0x1b00u; /* mvneq.w r0, #0x1b00 */
    } else {
        r0 = 0;
    }
    return r0;
}

/*
 * fn_08284138 — S865 CM4 image, flash 0x08284138, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   adds r1, #0x24
 *   subs r3, r1, r0
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08284138(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1 + 0x24;
    uint32_t r3 = r1 - a0;
    uint32_t r0 = 0 - r3;
    uint32_t c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */

    r0 = r0 + r3 + c;
    return r0;
}

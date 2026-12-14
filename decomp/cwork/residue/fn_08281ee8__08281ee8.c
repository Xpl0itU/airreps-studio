/*
 * fn_08281ee8 — S865 CM4 image, flash 0x08281ee8, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [r0]
 *   subs r3, r1, r0
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08281ee8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r3 = a1 - r0;
    uint32_t carry = (r3 == 0) ? 1u : 0u;   /* rsbs: C set when no borrow, i.e. r3 == 0 */

    r0 = 0u - r3;
    r0 = r0 + r3 + carry;
    return r0;
}

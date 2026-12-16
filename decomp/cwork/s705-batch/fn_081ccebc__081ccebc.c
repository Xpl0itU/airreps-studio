/*
 * fn_081ccebc — S705 CM4 image, flash 0x081ccebc, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #8
 *   bhi .L81cceca_081ccebc
 *   cbz r0, .L81ccece_081ccebc
 *   subs r3, r0, #7
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 * .L81cceca_081ccebc:
 *   movs r0, #0
 *   bx lr
 * .L81ccece_081ccebc:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ccebc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    if (a0 > 8u) {
        return 0u;
    }
    if (a0 == 0u) {
        return 1u;
    }
    uint32_t r3 = a0 - 7u;
    uint32_t r0 = 0u - r3;
    uint32_t carry = (r3 == 0u) ? 1u : 0u;
    r0 = r0 + r3 + carry;
    return r0;
}

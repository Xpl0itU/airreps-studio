/*
 * fn_081ca44e — S705 CM4 image, flash 0x081ca44e, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   mov.w r4, #0x400
 *   add.w r4, r4, #0x32
 *   ands.w r5, r0, #0x80000000
 *   it mi
 *   rsbmi r0, r0, #0
 *   mov.w r1, #0
 *   b ext_081ca2e4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ca2e4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ca44e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x400u;
    uint32_t r5;
    uint32_t r0 = a0;
    r4 = r4 + 0x32u;
    r5 = r0 & 0x80000000u;
    (void)r4;
    if (r5 != 0) {
        r0 = 0u - r0;
    }
    return ext_081ca2e4(r0, 0u, a2, a3);
}

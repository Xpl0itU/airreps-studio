/*
 * fn_0833d35e — S605 CM4 image, flash 0x0833D35E, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, r4
 *   movs r0, r0
 *   movs r0, r0
 *   adds r5, #0
 *   b ext_0833cd32
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833cd32(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833d35e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;

    a0 = r4;
    a0 = a0;
    a0 = a0;
    r5 = r5 + 0;
    return ext_0833cd32(a0, a1, a2, a3);
}

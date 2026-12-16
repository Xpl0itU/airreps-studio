/*
 * fn_0820e466 — S705 CM4 image, flash 0x0820e466, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L820e46c_0820e466
 *   b.w ext_08301c48
 *   0e46c_0820e466:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301c48(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e466(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 == 0) goto L820e46c_0820e466;
    return ext_08301c48(r0, a1, a2, a3);
L820e46c_0820e466:
    return r0;
}

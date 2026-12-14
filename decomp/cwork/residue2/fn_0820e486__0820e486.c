/*
 * fn_0820e486 — S865 CM4 image, flash 0x0820e486, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L820e48c_0820e486
 *   b.w ext_08309e90
 * .L820e48c_0820e486:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e486(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    return ext_08309e90(a0, a1, a2, a3);
}

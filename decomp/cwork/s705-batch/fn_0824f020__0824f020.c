/*
 * fn_0824f020 — S705 CM4 image, flash 0x0824f020, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r1, .L824f024_0824f020
 *   strb r0, [r1]
 * .L824f024_0824f020:
 *   cbz r2, .L824f02a_0824f020
 *   lsrs r0, r0, #0x10
 *   strb r0, [r2]
 * .L824f02a_0824f020:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0824f020(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 != 0) {
        *(uint8_t *)(uintptr_t)a1 = (uint8_t)a0;
    }
    if (a2 != 0) {
        a0 >>= 0x10;
        *(uint8_t *)(uintptr_t)a2 = (uint8_t)a0;
    }
    return a0;
}

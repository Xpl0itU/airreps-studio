/*
 * fn_083378f8 — S705 CM4 image, flash 0x083378f8, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L83378fe_083378f8
 *   b.w ext_08336b76
 *   .L83378fe_083378f8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08336b76(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083378f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return ext_08336b76(a0, a1, a2, a3);
    }
    return a0;
}

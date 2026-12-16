/*
 * fn_081fc5f8 — S705 CM4 image, flash 0x081fc5f8, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L81fc5fe_081fc5f8
 *   b.w ext_08301298
 * .L81fc5fe_081fc5f8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fc5f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    return ext_08301298(a0, a1, a2, a3);
}

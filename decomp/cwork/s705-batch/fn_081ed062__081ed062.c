/*
 * fn_081ed062 — S705 CM4 image, flash 0x081ed062, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L81ed066_081ed062
 *   subs r0, #0xc
 * .L81ed066_081ed062:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ed062(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 != 0) {
        r0 = r0 - 0xc;
    }
    return r0;
}

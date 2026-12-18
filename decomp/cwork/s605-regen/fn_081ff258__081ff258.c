/*
 * fn_081ff258 — S605 CM4 image, flash 0x081FF258, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   adds r0, r4, #4
 *   b ext_081ff22e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff22e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ff258(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x4c;
    uint32_t r0 = r4 + 4;
    return ext_081ff22e(r0, a1, a2, a3);
}

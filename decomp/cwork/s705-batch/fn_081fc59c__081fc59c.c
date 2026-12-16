/*
 * fn_081fc59c — S705 CM4 image, flash 0x081fc59c, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #1
 *   b.w ext_081fc3a0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc3a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fc59c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 1;
    return ext_081fc3a0(a0, a1, a2, r3);
}

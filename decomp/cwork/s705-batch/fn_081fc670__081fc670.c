/*
 * fn_081fc670 — S705 CM4 image, flash 0x081fc670, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov.w r1, #-1
 *   b.w ext_08302388
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302388(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fc670(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0xffffffffu;
    return ext_08302388(a0, r1, a2, a3);
}

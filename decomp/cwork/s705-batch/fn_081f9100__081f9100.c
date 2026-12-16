/*
 * fn_081f9100 — S705 CM4 image, flash 0x081f9100, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0
 *   b.w ext_081f9088
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f9088(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f9100(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081f9088(0, a1, a2, a3);
}

/*
 * fn_08256110 — S705 CM4 image, flash 0x08256110, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0
 *   bl ext_0825c41c
 *   movs r0, #6
 *   b ext_08255f60
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08255f60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c41c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08256110(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0825c41c(0, a1, a2, a3);
    return ext_08255f60(6, a1, a2, a3);
}

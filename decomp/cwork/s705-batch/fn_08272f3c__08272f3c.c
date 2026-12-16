/*
 * fn_08272f3c — S705 CM4 image, flash 0x08272f3c, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0
 *   b ext_08272ed2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08272ed2(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08272f3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08272ed2(0, a1, a2, a3);
}

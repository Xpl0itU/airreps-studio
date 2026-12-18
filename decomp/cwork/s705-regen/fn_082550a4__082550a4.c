/*
 * fn_082550a4 — S705 CM4 image, flash 0x082550A4, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #1
 *   b ext_0825502e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825502e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082550a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0825502e(1, a1, a2, a3);
}

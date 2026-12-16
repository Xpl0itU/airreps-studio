/*
 * fn_0833795c — S705 CM4 image, flash 0x0833795c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #3
 *   movs r1, #0
 *   movs r0, #1
 *   b.w ext_08335a28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08335a28(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833795c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08335a28(1, 0, 3, a3);
}

/*
 * fn_0821fa96 — S605 CM4 image, flash 0x0821FA96, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_0821f748
 *   b ext_0821fa5c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f748(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821fa5c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821fa96(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = ext_0821f748(a0, a1, a2, a3);
    return ext_0821fa5c(a0, a1, a2, a3);
}

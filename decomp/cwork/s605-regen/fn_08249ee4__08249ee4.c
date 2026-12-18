/*
 * fn_08249ee4 — S605 CM4 image, flash 0x08249EE4, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0
 *   b ext_08249e5c
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_08249e5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08249ee4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0;
    return ext_08249e5c(r0, a1, a2, a3);
}

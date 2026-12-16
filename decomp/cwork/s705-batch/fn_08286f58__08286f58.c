/*
 * fn_08286f58 — S705 CM4 image, flash 0x08286f58, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #0x43
 *   subs r0, #0x2c
 *   b.w ext_08288c00
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08288c00(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08286f58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08288c00(a0 - 0x2c, 0x43, 0, a3);
}

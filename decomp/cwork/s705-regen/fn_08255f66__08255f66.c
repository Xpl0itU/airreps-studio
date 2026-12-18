/*
 * fn_08255f66 — S705 CM4 image, flash 0x08255F66, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0
 *   bl ext_08259c8c
 *   movs r1, #0
 *   movs r0, #1
 *   b ext_08255f22
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08255f22(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259c8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08255f66(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_08259c8c(0, a1, a2, a3);
    return ext_08255f22(1, 0, a2, a3);
}

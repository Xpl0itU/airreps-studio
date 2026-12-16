/*
 * fn_081d344a — S705 CM4 image, flash 0x081d344a, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #0xf
 *   movw.w r0, #0x32e
 *   b.w ext_081d11ec
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d344a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d11ec(0x32e, 0xf, 0, a3);
}

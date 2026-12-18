/*
 * fn_08258172 — S605 CM4 image, flash 0x08258172, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0
 *   bl ext_0825e578
 *   movs r0, #6
 *   b ext_08257fb8
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_08257fb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08258172(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = 0;
    ext_0825e578(a0, a1, a2, a3);
    a0 = 6;
    return ext_08257fb8(a0, a1, a2, a3);
}

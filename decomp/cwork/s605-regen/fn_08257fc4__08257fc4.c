/*
 * fn_08257fc4 — S605 CM4 image, flash 0x08257FC4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0
 *   bl ext_0825bd20
 *   movs r1, #0
 *   movs r0, #1
 *   b ext_08257f7a
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_08257f7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825bd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08257fc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_0825bd20(0u, a1, a2, a3);
    a1 = 0u;
    a0 = 1u;
    return ext_08257f7a(1u, 0u, a2, a3);
}

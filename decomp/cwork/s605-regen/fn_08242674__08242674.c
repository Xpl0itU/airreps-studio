/*
 * fn_08242674 — S605 CM4 image, flash 0x08242674, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #1
 *   bl ext_082424bc
 *   b ext_082425d6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082424bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082425d6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08242674(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = 1;
    a0 = ext_082424bc(a0, a1, a2, a3);
    return ext_082425d6(a0, a1, a2, a3);
}

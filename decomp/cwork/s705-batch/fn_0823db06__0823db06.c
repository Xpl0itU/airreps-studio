/*
 * fn_0823db06 — S705 CM4 image, flash 0x0823db06, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #1
 *   b.w ext_0823dadc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823dadc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823db06(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0823dadc(1, a1, a2, a3);
}

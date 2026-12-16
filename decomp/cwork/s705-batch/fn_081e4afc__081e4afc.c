/*
 * fn_081e4afc — S705 CM4 image, flash 0x081e4afc, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #0xd
 *   uxtb r0, r0
 *   b.w ext_081e2f34
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2f34(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4afc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081e2f34(a0 & 0xffu, 0xdu, 0, a3);
}

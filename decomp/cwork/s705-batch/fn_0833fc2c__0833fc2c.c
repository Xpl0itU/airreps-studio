/*
 * fn_0833fc2c — S705 CM4 image, flash 0x0833fc2c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   adds r1, #1
 *   adds r0, #1
 *   uxtb r1, r1
 *   uxtb r0, r0
 *   b.w ext_0833fc04
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833fc04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833fc2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0833fc04((a0 + 1) & 0xff, (a1 + 1) & 0xff, a2, a3);
}

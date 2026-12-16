/*
 * fn_0825be02 — S705 CM4 image, flash 0x0825be02, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   lsls r1, r0, #8
 *   movs r0, #0x3b
 *   b.w ext_082407d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082407d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825be02(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0 << 8;
    uint32_t r0 = 0x3b;
    return ext_082407d4(r0, r1, a2, a3);
}

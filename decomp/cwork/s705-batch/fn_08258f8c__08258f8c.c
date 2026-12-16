/*
 * fn_08258f8c — S705 CM4 image, flash 0x08258f8c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #1
 *   orr.w r1, r1, r0, lsl #8
 *   movs r0, #0x3b
 *   b.w ext_082407d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082407d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08258f8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = 1;
    r1 = r1 | (r0 << 8);
    r0 = 0x3b;
    return ext_082407d4(r0, r1, r2, r3);
}

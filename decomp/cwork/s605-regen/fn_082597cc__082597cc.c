/*
 * fn_082597cc — S605 CM4 image, flash 0x082597CC, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r4
 *   bl ext_08258e04
 *   b ext_08259434
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08258e04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082597cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    a0 = r4;
    ext_08258e04(a0, a1, a2, a3);
    return ext_08259434(a0, a1, a2, a3);
}

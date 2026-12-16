/*
 * fn_082534ce — S705 CM4 image, flash 0x082534ce, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * movs r2, #0
 * movs r1, #0xd
 * mov r0, r2
 * b.w ext_082527c0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082527c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082534ce(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0xd;
    uint32_t r0 = r2;
    return ext_082527c0(r0, r1, r2, a3);
}

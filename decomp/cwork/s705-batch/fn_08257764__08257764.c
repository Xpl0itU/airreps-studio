/*
 * fn_08257764 — S705 CM4 image, flash 0x08257764, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r4
 *   bl ext_08256d9c
 *   b ext_082573cc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08256d9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082573cc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08257764(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = 0;
    r0 = r4;
    r0 = ext_08256d9c(r0, r1, r2, r3);
    return ext_082573cc(r0, r1, r2, r3);
}

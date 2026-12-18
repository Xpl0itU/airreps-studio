/*
 * fn_08257852 — S705 CM4 image, flash 0x08257852, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r6
 *   mov r1, sb
 *   mov r0, r4
 *   bl ext_0825b430
 *   b ext_082573cc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082573cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b430(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08257852(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r6 = 0;
    uint32_t sb = 0;

    r2 = r6;
    r1 = sb;
    r0 = r4;
    r0 = ext_0825b430(r0, r1, r2, r3);
    return ext_082573cc(r0, r1, r2, r3);
}

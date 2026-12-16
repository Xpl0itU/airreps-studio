/*
 * fn_082e2874 — S705 CM4 image, flash 0x082e2874, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #8]
 *   movs r2, #0x10
 *   movs r1, #0
 *   b.w ext_08262838
 *   .word 0x04298478  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e2874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x04298478;
    uint32_t r2 = 0x10;
    uint32_t r1 = 0;
    return ext_08262838(r0, r1, r2, a3);
}

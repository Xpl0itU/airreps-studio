/*
 * fn_0822bdac — S705 CM4 image, flash 0x0822bdac, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #4]
 *   movs r1, #0x26
 *   b.w ext_0822b04c
 *   .word 0x08309a00  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822b04c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822bdac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x08309a00;
    uint32_t r1 = 0x26;
    return ext_0822b04c(r0, r1, a2, a3);
}

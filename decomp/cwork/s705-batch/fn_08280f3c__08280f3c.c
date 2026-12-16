/*
 * fn_08280f3c — S705 CM4 image, flash 0x08280f3c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #8]
 *   movs r3, #0xbd
 *   movs r1, #0x28
 *   movs r0, #0
 *   b.w ext_0827e55c
 *   .word 0x083250d1  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e55c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08280f3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x083250d1;
    uint32_t r3 = 0xbd;
    uint32_t r1 = 0x28;
    uint32_t r0 = 0;
    return ext_0827e55c(r0, r1, r2, r3);
}

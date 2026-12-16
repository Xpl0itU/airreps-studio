/*
 * fn_08294d40 — S705 CM4 image, flash 0x08294d40, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   mov.w r2, #0x6d0
 *   b.w ext_0826404c
 *   .word 0x08326790  @ pool +0xc
 *   .word 0x0832677d  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294d40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0826404c(0x0832677d, 0x08326790, 0x6d0, a3);
}

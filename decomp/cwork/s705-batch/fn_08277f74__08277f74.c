/*
 * fn_08277f74 — S705 CM4 image, flash 0x08277f74, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   sub.w r1, r0, #0x1c
 *   ldr r2, [pc, #8]
 *   movw.w r3, #0x9fb
 *   movs r0, #0
 *   b.w ext_0827e728
 *   .word 0x08324869  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e728(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08277f74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0827e728(0, a0 - 0x1c, 0x08324869, 0x9fb);
}

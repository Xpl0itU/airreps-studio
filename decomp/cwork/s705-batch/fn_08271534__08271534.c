/*
 * fn_08271534 — S705 CM4 image, flash 0x08271534, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r1, [pc, #0x10]
 *   mov r2, r0
 *   ldr.w r0, [r3, #0x170]
 *   b.w ext_0827e16a
 *   .word 0x14241034  @ pool +0x10
 *   .word 0x08271199  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e16a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08271534(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)0x14241034u + 0x170);
    return ext_0827e16a(r0, 0x08271199u, a0, a3);
}

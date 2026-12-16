/*
 * fn_08279204 — S705 CM4 image, flash 0x08279204, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r0
 *   ubfx.w r0, r0, #0, #0x17
 *   ldr r3, [pc, #0xc]
 *   ldrh.w r2, [r1, #0x44]
 *   orr.w r0, r0, #0x5c000000
 *   b.w ext_0827ef2c
 *   .word 0x082791bd  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827ef2c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08279204(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = a0 & 0x7fffff;
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 0x44);
    r0 |= 0x5c000000;
    return ext_0827ef2c(r0, r1, r2, 0x082791bd);
}

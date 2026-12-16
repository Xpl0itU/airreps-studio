/*
 * fn_0834b2c4 — S705 CM4 image, flash 0x0834b2c4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   movw.w r2, #0x101c
 *   ldr r2, [r3, r2]
 *   ldr r1, [r2, #0x20]
 *   movw.w r2, #0x105d
 *   str r1, [r3, r2]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834b2c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uintptr_t)0x04025b98 + 0x101c);
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x20);
    *(uint32_t *)((uintptr_t)0x04025b98 + 0x105d) = r1;
    return a0;
}

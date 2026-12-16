/*
 * fn_08356728 — S705 CM4 image, flash 0x08356728, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldrh.w r0, [r3, #0x110]
 *   uxth r0, r0
 *   bx lr
 *   .word 0xb0010000  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356728(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = 0xb0010000;
    a0 = *(uint16_t *)((uint8_t *)(uintptr_t)a3 + 0x110);
    a0 = a0 & 0xffff;
    return a0;
}

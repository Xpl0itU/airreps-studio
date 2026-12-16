/*
 * fn_082d5888 — S705 CM4 image, flash 0x082d5888, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   str.w r0, [r3, #0x228]
 *   str.w r0, [r3, #0x22c]
 *   bx lr
 *   .word 0xb0010000  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d5888(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x228) = a0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x22c) = a0;
    return a0;
}

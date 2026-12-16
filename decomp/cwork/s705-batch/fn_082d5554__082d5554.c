/*
 * fn_082d5554 — S705 CM4 image, flash 0x082d5554, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #0xff
 *   str r2, [r3, #0x1c]
 *   movs r2, #0
 *   str r2, [r3, #0x14]
 *   bx lr
 *   .word 0x0402445c  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d5554(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x0402445c;
    uint32_t r2 = 0xff;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1c) = r2;
    r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x14) = r2;
    return a0;
}

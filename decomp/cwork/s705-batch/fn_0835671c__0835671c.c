/*
 * fn_0835671c — S705 CM4 image, flash 0x0835671c, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldr.w r0, [r3, #0x10c]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835671c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = 0xb0010000;
    a0 = *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0x10c);
    return a0;
}

/*
 * fn_08293a6c — S705 CM4 image, flash 0x08293a6c, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldr r0, [r3]
 *   bx lr
 *   .word 0x14241540  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08293a6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint32_t *)(uintptr_t)0x14241540;
}

/*
 * fn_081f75d8 — S705 CM4 image, flash 0x081f75d8, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   strb r0, [r3, #2]
 *   bx lr
 *   .word 0x142316d0  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f75d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)0x142316d0 + 2) = (uint8_t)a0;
    return a0;
}

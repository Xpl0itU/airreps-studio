/*
 * fn_0834e2d0 — S705 CM4 image, flash 0x0834e2d0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   movs r2, #1
 *   strb r2, [r3]
 *   bx lr
 *   .word 0x142415cd  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834e2d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 1;
    *(uint8_t *)(uintptr_t)0x142415cd = (uint8_t)r2;
    return a0;
}

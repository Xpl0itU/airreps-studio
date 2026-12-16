/*
 * fn_08219390 — S705 CM4 image, flash 0x08219390, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #0
 *   strb.w r2, [r3, #0x2c]
 *   bx lr
 *   .word 0x14233500  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08219390(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14233500;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x2c) = 0;
    return a0;
}

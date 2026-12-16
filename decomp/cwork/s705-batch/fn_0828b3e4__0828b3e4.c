/*
 * fn_0828b3e4 — S705 CM4 image, flash 0x0828b3e4, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   strh r0, [r3, #8]
 *   bx lr
 *   .word 0x14241420  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828b3e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0x14241420;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint16_t)r0;
    return r0;
}

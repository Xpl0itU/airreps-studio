/*
 * fn_081ce5e4 — S705 CM4 image, flash 0x081ce5e4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3, #0x18]
 *   ubfx.w r0, r0, #0x10, #9
 *   bx lr
 *   .word 0xa2060000  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ce5e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    uint32_t r3 = 0xa2060000u;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    return (r0 >> 16) & 0x1ffu;
}

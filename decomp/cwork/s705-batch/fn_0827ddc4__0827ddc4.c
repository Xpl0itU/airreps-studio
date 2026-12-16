/*
 * fn_0827ddc4 — S705 CM4 image, flash 0x0827ddc4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r2, [r0, #1]
 *   ldrb r0, [r0]
 *   orr.w r0, r0, r2, lsl #8
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827ddc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    uint32_t r0 = *(uint8_t *)(uintptr_t)a0;
    r0 = r0 | (r2 << 8);
    return r0;
}

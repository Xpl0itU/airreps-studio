/*
 * fn_082e2300 — S705 CM4 image, flash 0x082e2300, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov.w r3, #-0x50000000
 *   ldr.w r0, [r3, #0x11c]
 *   and.w r0, r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2300(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0000000u;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x11c);
    r0 &= 1u;
    return r0;
}

/*
 * fn_08235d3a — S705 CM4 image, flash 0x08235d3a, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strb.w r1, [r0, #0xe0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235d3a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe0) = (uint8_t)a1;
    return a0;
}

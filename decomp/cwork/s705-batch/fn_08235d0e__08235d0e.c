/*
 * fn_08235d0e — S705 CM4 image, flash 0x08235d0e, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   str.w r1, [r0, #0xec]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235d0e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xec) = a1;
    return a0;
}

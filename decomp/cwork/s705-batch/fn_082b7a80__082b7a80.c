/*
 * fn_082b7a80 — S705 CM4 image, flash 0x082b7a80, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r0, [r0, #0x2e0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b7a80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x2e0);
}

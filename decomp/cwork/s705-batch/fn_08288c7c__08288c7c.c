/*
 * fn_08288c7c — S705 CM4 image, flash 0x08288c7c, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r0, [r0, #0x1e]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08288c7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1e);
}

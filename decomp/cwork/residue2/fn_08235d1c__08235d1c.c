/*
 * fn_08235d1c — S865 CM4 image, flash 0x08235d1c, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strb.w r1, [r0, #0xe3]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235d1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe3) = (uint8_t)a1;
    return a0;
}

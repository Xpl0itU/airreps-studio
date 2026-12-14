/*
 * fn_082bb808 — S865 CM4 image, flash 0x082bb808, 6 bytes.
 * Module: bt/dm2l/lm [bt/dm2l/lm]. Names registry: names.json.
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

uint32_t fn_082bb808(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (uint32_t)*(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x2e0);
}

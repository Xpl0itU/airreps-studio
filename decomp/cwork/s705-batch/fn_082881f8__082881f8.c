/*
 * fn_082881f8 — S705 CM4 image, flash 0x082881f8, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   str r1, [r0, #0x30]
 *   adds r0, #0x2c
 *   b.w ext_0827de50
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827de50(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082881f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x30) = a1;
    return ext_0827de50(a0 + 0x2c, a1, a2, a3);
}

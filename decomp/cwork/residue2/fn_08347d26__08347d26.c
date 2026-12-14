/*
 * fn_08347d26 — S865 CM4 image, flash 0x08347d26, 10 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strb.w r2, [r3, #0x2a]
 *   strb.w r2, [r3, #0x29]
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08347d26(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0x2a) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0x29) = (uint8_t)a2;
    return a0;
}

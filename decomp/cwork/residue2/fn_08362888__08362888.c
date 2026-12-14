/*
 * fn_08362888 — S865 CM4 image, flash 0x08362888, 4 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   str r0, [r2, r6]
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08362888(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0; /* r6 is not set on entry: value unknown */
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + r6) = a0;
    return a0;
}

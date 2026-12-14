/*
 * fn_082d57ec — S865 CM4 image, flash 0x082d57ec, 6 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   str.w r1, [r0, r2, lsl #2]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d57ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (a2 << 2)) = a1;
    return a0;
}

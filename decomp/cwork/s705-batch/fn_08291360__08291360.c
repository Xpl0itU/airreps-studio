/*
 * fn_08291360 — S705 CM4 image, flash 0x08291360, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [r0, #4]
 *   subs r3, r0, r1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08291360(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) - a1;
    uint32_t r0 = 0u - r3;
    uint32_t c = (r3 == 0) ? 1u : 0u;
    r0 = r0 + r3 + c;
    return r0;
}

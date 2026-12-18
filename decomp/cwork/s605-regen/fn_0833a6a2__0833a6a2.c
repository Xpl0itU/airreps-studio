/*
 * fn_0833a6a2 — S605 CM4 image, flash 0x0833A6A2, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r3, [r4, #0x28]
 *   bic.w r3, r3, #1
 *   strb.w r3, [r4, #0x28]
 *   b ext_0833a622
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833a622(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833a6a2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x28);
    r3 = r3 & ~1u;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x28) = (uint8_t)r3;
    return ext_0833a622(a0, a1, a2, r3);
}

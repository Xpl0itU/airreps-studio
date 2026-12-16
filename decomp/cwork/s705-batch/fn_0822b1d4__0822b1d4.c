/*
 * fn_0822b1d4 — S705 CM4 image, flash 0x0822b1d4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr.w r2, [r0, #0x404]
 *   ldrh.w r1, [r0, #0x400]
 *   b.w ext_0822ae68
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822ae68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822b1d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x404);
    uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x400);
    return ext_0822ae68(a0, r1, r2, a3);
}

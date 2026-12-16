/*
 * fn_0822b1e0 — S705 CM4 image, flash 0x0822b1e0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [r0, #8]
 *   ldrh r1, [r0, #4]
 *   ldr r0, [r0]
 *   b.w ext_0822ae68
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822ae68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822b1e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    return ext_0822ae68(r0, r1, r2, a3);
}

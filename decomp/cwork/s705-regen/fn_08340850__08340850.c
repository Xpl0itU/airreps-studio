/*
 * fn_08340850 — S705 CM4 image, flash 0x08340850, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r2, #0x5c]
 *   sub.w r3, r3, r0, lsl #2
 *   bic.w r3, r3, #0xf0000000
 *   str r3, [r2, #0x5c]
 *   strh r1, [r4, #0x18]
 *   b ext_0834073a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834073a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08340850(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r4 = 0;

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x5c);
    r3 = r3 - (a0 << 2);
    r3 = r3 & ~0xf0000000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x5c) = r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x18) = (uint16_t)a1;
    return ext_0834073a(a0, a1, a2, r3);
}

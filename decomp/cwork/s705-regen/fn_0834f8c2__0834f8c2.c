/*
 * fn_0834f8c2 — S705 CM4 image, flash 0x0834F8C2, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0xcb
 *   str.w r3, [r6, #0x310]
 *   movs r3, #2
 *   strb.w r3, [r6, #0x1a4]
 *   movs r3, #3
 *   b ext_0834f55a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834f55a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834f8c2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0;
    uint32_t r3;

    r3 = 0xcb;
    *(uint32_t *)((uint8_t *)(uintptr_t)r6 + 0x310) = r3;
    r3 = 2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r6 + 0x1a4) = (uint8_t)r3;
    r3 = 3;
    return ext_0834f55a(a0, a1, a2, r3);
}

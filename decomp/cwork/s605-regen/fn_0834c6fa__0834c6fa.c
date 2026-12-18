/*
 * fn_0834c6fa — S605 CM4 image, flash 0x0834C6FA, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_0835a368
 *   adds r0, #0xf0
 *   bic.w r0, r0, #0xf0000000
 *   str.w r0, [r5, #0x26c]
 *   b ext_0834c06e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834c06e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835a368(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834c6fa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r5 = 0;

    r0 = ext_0835a368(a0, a1, a2, a3);
    r0 += 0xf0;
    r0 &= ~0xf0000000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 0x26c) = r0;
    return ext_0834c06e(r0, a1, a2, a3);
}

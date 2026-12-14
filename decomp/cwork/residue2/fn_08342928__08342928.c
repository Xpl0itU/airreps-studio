/*
 * fn_08342928 — S865 CM4 image, flash 0x08342928, 12 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strd.w r5, r4, [r3, #8]
 *   mvn.w r3, #0xe
 *   str r2, [r3]
 * .L8342932_08342928:
 *   b .L8342932_08342928
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08342928(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0; /* callee-saved register on entry, not an argument */
    uint32_t r5 = 0; /* callee-saved register on entry, not an argument */
    uint32_t r3 = a3;

    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8) = r5;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0xc) = r4;
    r3 = ~0xeu;
    *(uint32_t *)(uintptr_t)r3 = a2;

L8342932_08342928:
    goto L8342932_08342928;
}

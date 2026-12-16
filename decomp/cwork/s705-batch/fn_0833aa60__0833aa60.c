/*
 * fn_0833aa60 — S705 CM4 image, flash 0x0833aa60, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strd.w r5, r4, [r3, #8]
 *   mvn.w r3, #0xe
 *   str r2, [r3]
 * .L833aa6a_0833aa60:
 *   b .L833aa6a_0833aa60
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833aa60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    uint32_t r5;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 8) = r5;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 12) = r4;
    uint32_t r3 = ~0xeu;
    *(uint32_t *)(uintptr_t)r3 = a2;
L833aa6a_0833aa60:
    goto L833aa6a_0833aa60;
}

/*
 * fn_0833e6ac — S605 CM4 image, flash 0x0833E6AC, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strd.w r5, r4, [r3, #8]
 *   mvn.w r3, #0xe
 *   str r2, [r3]
 * .L833e6b6_0833e6ac:
 *   b .L833e6b6_0833e6ac
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833e6ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;

    (void)a0;
    (void)a1;

    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8) = r5;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 12) = r4;
    r3 = ~(uint32_t)0xe;
    *(uint32_t *)(uintptr_t)r3 = a2;
    for (;;) {
    }
}

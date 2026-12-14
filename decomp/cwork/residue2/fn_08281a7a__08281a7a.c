/*
 * fn_08281a7a — S865 CM4 image, flash 0x08281a7a, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #1]
 *   cmp r3, #0xe
 *   ite eq
 *   ldrbeq r0, [r0, #6]
 *   ldrbne r0, [r0, #3]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08281a7a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    uint32_t r0;

    if (r3 == 0xe) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
    } else {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    }
    return r0;
}

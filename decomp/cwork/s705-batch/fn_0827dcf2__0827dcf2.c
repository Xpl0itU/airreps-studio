/*
 * fn_0827dcf2 — S705 CM4 image, flash 0x0827dcf2, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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

uint32_t fn_0827dcf2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    if (r3 == 0xe) {
        return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
}

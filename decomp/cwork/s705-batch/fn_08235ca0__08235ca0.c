/*
 * fn_08235ca0 — S705 CM4 image, flash 0x08235ca0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0xc]
 *   add r1, r3
 *   ldr r3, [r0, #8]
 *   str r1, [r0, #0xc]
 *   cmp r1, r3
 *   itt eq
 *   moveq r3, #0
 *   streq r3, [r0, #0xc]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235ca0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r1 = a1 + r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r1;
    if (r1 == r3) {
        r3 = 0;
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    }
    return a0;
}

/*
 * fn_083475ec — S865 CM4 image, flash 0x083475ec, 28 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r0
 *   ldr r0, [r0, #4]
 *   cmp r3, r0
 *   itttt ne
 *   ldrdne.w r2, r3, [r0]
 *   strne r3, [r2, #4]
 *   ldrne r2, [r0]
 *   strne r2, [r3]
 *   ite eq
 *   moveq r0, #0
 *   strdne.w r0, r0, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083475ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r2;

    if (r3 != r0) {
        /* itttt ne */
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0); /* ldrdne.w r2, r3, [r0] */
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
        *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r3;
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0);
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r2;
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0) = r0; /* strdne.w r0, r0, [r0] */
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4) = r0;
    } else {
        r0 = 0;
    }
    return r0;
}

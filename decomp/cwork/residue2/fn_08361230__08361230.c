/*
 * fn_08361230 — S865 CM4 image, flash 0x08361230, 22 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   ldrd.w r2, r3, [r1]
 *   ldrd.w r4, r5, [r0]
 *   cmp r5, r3
 *   itte eq
 *   cmpeq r4, r2
 *   moveq r0, #1
 *   movne r0, #0
 *   pop {r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08361230(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0;

    if (r5 == r3) {
        if (r4 == r2) {
            r0 = 1;
        } else {
            r0 = 0;
        }
    } else {
        r0 = 0;
    }
    return r0;
}

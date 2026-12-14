/*
 * fn_08235ca8 — S865 CM4 image, flash 0x08235ca8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrd.w r3, r4, [r0, #0xc]
 *   cmp r3, r4
 *   it lt
 *   ldrlt r3, [r0, #8]
 *   ldr r0, [r0, #4]
 *   subs r3, r3, r4
 *   add r4, r0
 *   str r4, [r1]
 *   str r3, [r2]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235ca8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint32_t base = a0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)base + 0xc);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)base + 0x10);
    uint32_t r0;

    if ((int32_t)r3 < (int32_t)r4) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)base + 8);
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)base + 4);
    r3 = r3 - r4;
    r4 = r4 + r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = r3;
    return r0;
}

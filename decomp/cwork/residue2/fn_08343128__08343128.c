/*
 * fn_08343128 — S865 CM4 image, flash 0x08343128, 16 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr.w r2, [r3, r0, lsl #2]
 *   ldr r3, [r2, #0x20]
 *   ldr r2, [r2, #0x1c]
 *   subs r3, r3, r2
 *   str r3, [r1]
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08343128(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a3 + (a0 << 2));
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x20);

    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x1c);
    r3 = r3 - r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r3;
    return 0;
}

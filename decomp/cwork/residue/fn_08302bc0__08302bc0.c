/*
 * fn_08302bc0 — S865 CM4 image, flash 0x08302bc0, 20 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0, #8]
 *   subs r1, r3, r1
 *   subs r1, #1
 *   itt mi
 *   ldrmi r3, [r0, #4]
 *   addmi r1, r1, r3
 *   ldr r3, [r0]
 *   ldr.w r0, [r3, r1, lsl #2]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08302bc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r1 = r3 - a1;

    r1 = r1 - 1;
    if ((int32_t)r1 < 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
        r1 = r1 + r3;
    }
    r3 = *(uint32_t *)(uintptr_t)a0;
    return *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (r1 << 2));
}

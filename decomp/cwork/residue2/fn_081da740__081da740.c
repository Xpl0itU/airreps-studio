/*
 * fn_081da740 — S865 CM4 image, flash 0x081da740, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [r0, #8]
 *   ldrd.w r3, r0, [r0]
 *   cmp r3, r0
 *   itee hs
 *   subhs r0, r3, r0
 *   rsblo.w r0, r0, r2, lsl #1
 *   addlo r0, r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081da740(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);

    if (r3 >= r0) {
        r0 = r3 - r0;
    } else {
        r0 = (r2 << 1) - r0; /* rsblo.w r0, r0, r2, lsl #1 */
        r0 = r0 + r3;
    }
    return r0;
}

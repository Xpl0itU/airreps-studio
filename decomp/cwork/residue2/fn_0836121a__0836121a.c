/*
 * fn_0836121a — S865 CM4 image, flash 0x0836121a, 22 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrd.w r2, r3, [r0]
 *   ldrd.w r0, r1, [r1]
 *   cmp r1, r3
 *   it eq
 *   cmpeq r0, r2
 *   ite lo
 *   movlo r0, #1
 *   movhs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0836121a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0);
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t lo;

    if (r1 == r3) {
        lo = (r0 < r2); /* cmpeq r0, r2 */
    } else {
        lo = (r1 < r3); /* cmp r1, r3 */
    }
    if (lo) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}

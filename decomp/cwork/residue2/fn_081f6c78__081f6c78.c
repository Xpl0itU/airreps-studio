/*
 * fn_081f6c78 — S865 CM4 image, flash 0x081f6c78, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L81f6c94_081f6c78
 *   ldrb r3, [r0, #3]
 *   ldrb r0, [r0, #2]
 *   cbnz r3, .L81f6c8a_081f6c78
 *   ands.w r0, r0, #3
 *   it ne
 *   movne r0, #1
 *   bx lr
 * .L81f6c8a_081f6c78:
 *   and.w r0, r0, #3
 *   subs r3, r0, #3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 * .L81f6c94_081f6c78:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f6c78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    uint32_t c;

    if (r0 == 0) {
        goto L81f6c94_081f6c78;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 3);
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 2);
    if (r3 != 0) {
        goto L81f6c8a_081f6c78;
    }
    r0 = r0 & 3u;
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;

L81f6c8a_081f6c78:
    r0 = r0 & 3u;
    r3 = r0 - 3;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;

L81f6c94_081f6c78:
    return r0;
}

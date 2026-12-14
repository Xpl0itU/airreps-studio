/*
 * fn_08281f50 — S865 CM4 image, flash 0x08281f50, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L8281f60_08281f50
 *   ldrb r0, [r3, #4]
 *   ldrb r3, [r1]
 *   subs r3, r0, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 * .L8281f60_08281f50:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08281f50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r0;
    uint32_t c;

    if (r3 == 0) {
        goto L8281f60_08281f50;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0);
    r3 = r0 - r3;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;
    return r0;

L8281f60_08281f50:
    return 1;
}

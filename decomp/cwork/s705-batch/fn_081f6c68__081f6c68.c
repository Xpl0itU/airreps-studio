/*
 * fn_081f6c68 — S705 CM4 image, flash 0x081f6c68, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L81f6c84_081f6c68
 *   ldrb r3, [r0, #3]
 *   ldrb r0, [r0, #2]
 *   cbnz r3, .L81f6c7a_081f6c68
 *   ands.w r0, r0, #3
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .L81f6c7a_081f6c68:
 *   and.w r0, r0, #3
 *   subs r3, r0, #3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L81f6c84_081f6c68:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f6c68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0;
    }
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    if (r3 != 0) {
        r0 = r0 & 3;
        return (r0 == 3) ? 1 : 0;
    }
    r0 = r0 & 3;
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}

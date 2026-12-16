/*
 * fn_081cc1e6 — S705 CM4 image, flash 0x081cc1e6, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   orr.w r3, r3, #0x100
 *   orr.w r1, r2, r1, lsl #8
 *   str r1, [r0, #0x24]
 *   str r3, [r0, #0x48]
 *   movs r3, #3
 *   strb r3, [r0, #0x18]
 *   ldrb r3, [r0, #0xe]
 *   orr.w r3, r3, #1
 *   strb r3, [r0, #0xe]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc1e6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;
    uint32_t r3 = a3;
    r3 = r3 | 0x100;
    r1 = a2 | (r1 << 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x24) = r1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x48) = r3;
    r3 = 3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = (uint8_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe);
    r3 = r3 | 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint8_t)r3;
    return a0;
}

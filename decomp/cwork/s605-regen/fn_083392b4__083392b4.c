/*
 * fn_083392b4 — S605 CM4 image, flash 0x083392B4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   ldr r1, [r3]
 *   ldr r0, [r2, #0x18]
 *   ldr r2, [r3]
 *   ldr r3, [r1, #0x2c]
 *   rsb.w r3, r3, #0xf
 *   str r3, [r2, #0x18]
 *   bx lr
 *   .word 0x1420af60
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083392b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1420af60;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r1 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x18);
    r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 0x2c);
    r3 = 0xf - r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x18) = r3;
    return r0;
}

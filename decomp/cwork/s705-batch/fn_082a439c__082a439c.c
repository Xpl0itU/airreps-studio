/*
 * fn_082a439c — S705 CM4 image, flash 0x082a439c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [r0, #4]
 *   ldr r3, [r0]
 *   orrs r3, r2
 *   ldr r2, [r0, #8]
 *   orrs r3, r2
 *   ldr r2, [r0, #0xc]
 *   orrs r3, r2
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082a439c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    r3 |= r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    r3 |= r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    r3 |= r2;
    return r3 == 0 ? 1 : 0;
}

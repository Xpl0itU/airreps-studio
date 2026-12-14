/*
 * fn_082b5480 — S865 CM4 image, flash 0x082b5480, 30 bytes.
 * Module: bt/dm2l/ll [bt/dm2l/ll]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   add r0, r3
 *   ldrh.w r3, [r0, #5]
 *   strh r3, [r1, #6]
 *   ldrh.w r3, [r0, #7]
 *   strh r3, [r1, #8]
 *   ldrh.w r3, [r0, #1]
 *   strh r3, [r1, #2]
 *   ldrh.w r3, [r0, #3]
 *   strh r3, [r1, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b5480(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r0 = a0 + r3;

    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 5);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 6) = (uint16_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 7);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 8) = (uint16_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 1);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 2) = (uint16_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 3);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 4) = (uint16_t)r3;
    return r0;
}

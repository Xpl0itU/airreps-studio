/*
 * fn_0835d9c8 — S705 CM4 image, flash 0x0835d9c8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrd.w r3, r2, [r0]
 *   ldr r0, [r0, #8]
 *   add r3, r2
 *   add r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835d9c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    r3 = r3 + r2;
    r0 = r0 + r3;
    return r0;
}

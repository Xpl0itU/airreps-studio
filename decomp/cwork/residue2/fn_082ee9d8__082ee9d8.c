/*
 * fn_082ee9d8 — S865 CM4 image, flash 0x082ee9d8, 30 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   mov.w r4, #0x900
 *   str r4, [r1]
 *   mov.w r1, #0x1000
 *   str r1, [r0]
 *   movw.w r0, #0x2c24
 *   str r0, [r2]
 *   movs r2, #0
 *   str r2, [r3]
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ee9d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x900;
    uint32_t r1;
    uint32_t r0;
    uint32_t r2;

    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r4;
    r1 = 0x1000;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0) = r1;
    r0 = 0x2c24;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = r0;
    r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0) = r2;
    return r0;
}

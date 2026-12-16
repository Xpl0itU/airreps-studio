/*
 * fn_082c7476 — S705 CM4 image, flash 0x082c7476, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r2]
 *   push {r4}
 *   adds r4, r2, r3
 *   orr.w r1, r1, #0x6e
 *   strb r1, [r2, r3]
 *   strh.w r0, [r4, #1]
 *   ldr.w r4, [sp], #4
 *   movs r1, #1
 *   mov r0, r2
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c7476(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a2;
    uint32_t r4 = a2 + r3;
    uint32_t r1 = a1 | 0x6e;
    *(uint8_t *)(uintptr_t)(a2 + r3) = (uint8_t)r1;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 1) = (uint16_t)a0;
    r1 = 1;
    return ext_082cd418(a2, r1, a2, r3);
}

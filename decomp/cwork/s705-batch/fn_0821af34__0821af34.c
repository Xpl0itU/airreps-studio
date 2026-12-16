/*
 * fn_0821af34 — S705 CM4 image, flash 0x0821af34, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r1]
 *   strb r3, [r2, #0xb]
 *   ldrh r3, [r1, #8]
 *   strh r3, [r2, #8]
 *   ldrb r3, [r1, #0xa]
 *   strb r3, [r2, #0xa]
 *   ldrh r3, [r1, #0xc]
 *   strh r3, [r2, #6]
 *   mov r0, r2
 *   adds r1, #1
 *   movs r2, #6
 *   b.w ext_0820e48a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e48a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821af34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1);
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xb) = (uint8_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 8);
    *(uint16_t *)((uint8_t *)(uintptr_t)a2 + 8) = (uint16_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0xa);
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xa) = (uint8_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 0xc);
    *(uint16_t *)((uint8_t *)(uintptr_t)a2 + 6) = (uint16_t)r3;
    uint32_t r0 = a2;
    uint32_t r1 = a1 + 1;
    uint32_t r2 = 6;
    return ext_0820e48a(r0, r1, r2, r3);
}

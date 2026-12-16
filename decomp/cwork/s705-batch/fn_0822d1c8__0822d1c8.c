/*
 * fn_0822d1c8 — S705 CM4 image, flash 0x0822d1c8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   strh.w r3, [r1, #0x400]
 *   movs r3, #0x10
 *   str.w r3, [r1, #0x404]
 *   mov r0, r1
 *   b.w ext_0822b1d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822b1d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822d1c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 0x400) = (uint16_t)r3;
    r3 = 0x10;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x404) = r3;
    uint32_t r0 = a1;
    return ext_0822b1d4(r0, a1, a2, r3);
}

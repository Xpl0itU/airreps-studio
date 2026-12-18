/*
 * fn_08289c86 — S605 CM4 image, flash 0x08289C86, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r3, [sp, #0x24]
 *   add r3, r4
 *   add r1, sp, #0x20
 *   ldrb.w r2, [r3, #0x5a]
 *   mov r0, r4
 *   bl ext_0828978c
 *   b ext_08289af8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828978c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08289af8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08289c86(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uintptr_t sp = 0;
    uint32_t r3;
    uint32_t r4 = 0;

    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)sp + 0x24);
    r3 = r3 + r4;
    a1 = (uint32_t)(uintptr_t)((uint8_t *)(uintptr_t)sp + 0x20);
    a2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x5a);
    a0 = r4;
    a0 = ext_0828978c(a0, a1, a2, r3);
    return ext_08289af8(a0, a1, a2, r3);
}

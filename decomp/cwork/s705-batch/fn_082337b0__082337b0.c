/*
 * fn_082337b0 — S705 CM4 image, flash 0x082337b0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r3, [sp, #7]
 *   strb r3, [r4, #1]
 *   ldrh.w r3, [sp, #8]
 *   b ext_08233724
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08233724(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082337b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stack_sp[4] = {0};
    uint32_t r4 = 0;
    uint32_t r3 = *(uint8_t *)((uint8_t *)stack_sp + 7);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 1) = (uint8_t)r3;
    r3 = *(uint16_t *)((uint8_t *)stack_sp + 8);
    return ext_08233724(a0, a1, a2, r3);
}

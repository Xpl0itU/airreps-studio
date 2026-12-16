/*
 * fn_082577f4 — S705 CM4 image, flash 0x082577f4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r1, [r5, #7]
 *   mov r0, r4
 *   bl ext_08256f00
 *   b ext_082573cc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08256f00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082573cc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082577f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = 0, r5 = 0;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 7);
    r0 = r4;
    r0 = ext_08256f00(r0, r1, r2, r3);
    return ext_082573cc(r0, r1, r2, r3);
}

/*
 * fn_08348aae — S705 CM4 image, flash 0x08348AAE, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_0835671c
 *   adds r0, #0xf0
 *   bic.w r0, r0, #0xf0000000
 *   str.w r0, [r5, #0x26c]
 *   b ext_08348422
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08348422(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835671c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08348aae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint32_t r0;

    r0 = ext_0835671c(a0, a1, a2, a3);
    r0 = r0 + 0xf0u;
    r0 = r0 & ~0xf0000000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 0x26c) = r0;
    return ext_08348422(r0, a1, a2, a3);
}

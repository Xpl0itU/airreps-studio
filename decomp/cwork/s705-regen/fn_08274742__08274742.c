/*
 * fn_08274742 — S705 CM4 image, flash 0x08274742, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr.w r3, [r5, #9]
 *   str.w r3, [r4, #0x194]
 *   movs r3, #0x13
 *   strb.w r3, [r8, #0x19]
 *   b ext_082746c0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082746c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08274742(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r8 = 0;
    uint32_t r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 9);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x194) = r3;
    r3 = 0x13;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)r8 + 0x19) = (uint8_t)r3;
    return ext_082746c0(a0, a1, a2, r3);
}

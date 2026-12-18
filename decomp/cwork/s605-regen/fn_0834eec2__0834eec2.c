/*
 * fn_0834eec2 — S605 CM4 image, flash 0x0834EEC2, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strb.w r3, [r8, #0xd]
 *   b ext_0834eeba
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834eeba(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834eec2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r8 = 0;

    *(uint8_t *)((uint8_t *)(uintptr_t)r8 + 0xd) = (uint8_t)a3;
    return ext_0834eeba(a0, a1, a2, a3);
}

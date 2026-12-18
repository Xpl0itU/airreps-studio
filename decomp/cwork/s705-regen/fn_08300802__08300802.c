/*
 * fn_08300802 — S705 CM4 image, flash 0x08300802, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   str r3, [r4]
 *   str r2, [r4, #4]
 *   b ext_083007b4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083007b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08300802(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = a2;
    return ext_083007b4(a0, a1, a2, a3);
}

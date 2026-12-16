/*
 * fn_082816ea — S705 CM4 image, flash 0x082816ea, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #9
 *   strb.w r3, [r0], #1
 *   b.w ext_082816c0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082816c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082816ea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 9;
    *(uint8_t *)(uintptr_t)a0 = (uint8_t)r3;
    return ext_082816c0(a0 + 1, a1, a2, r3);
}

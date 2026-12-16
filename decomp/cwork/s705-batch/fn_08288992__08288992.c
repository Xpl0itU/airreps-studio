/*
 * fn_08288992 — S705 CM4 image, flash 0x08288992, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #0x1e]
 *   cmp r3, #2
 *   bls .L828899c_08288992
 *   b.w ext_08281f50
 * .L828899c_08288992:
 *   b.w ext_08281d44
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281d44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281f50(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08288992(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1e);
    if (r3 <= 2)
        return ext_08281d44(a0, a1, a2, a3);
    return ext_08281f50(a0, a1, a2, a3);
}

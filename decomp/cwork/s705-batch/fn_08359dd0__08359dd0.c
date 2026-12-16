/*
 * fn_08359dd0 — S705 CM4 image, flash 0x08359dd0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r2, [r0]
 *   movs r1, #4
 *   strb r1, [r0, r2]
 *   movs r1, #7
 *   b.w ext_08356fc8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356fc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08359dd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint16_t *)(uintptr_t)a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2) = 4;
    return ext_08356fc8(a0, 7, r2, a3);
}

/*
 * fn_08358bd4 — S705 CM4 image, flash 0x08358bd4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #8
 *   strb r3, [r0]
 *   movs r3, #0x28
 *   strb r3, [r0, #1]
 *   movs r2, #7
 *   adds r1, #1
 *   adds r0, #2
 *   b.w ext_0833acd8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833acd8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08358bd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(uintptr_t)a0 = 8;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = 0x28;
    uint32_t r2 = 7;
    return ext_0833acd8(a0 + 2, a1 + 1, r2, a3);
}

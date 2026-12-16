/*
 * fn_082b7c24 — S705 CM4 image, flash 0x082b7c24, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   mov r1, r0
 *   strb.w r3, [r0, #0x256]
 *   movs r0, #2
 *   b.w ext_082b7b78
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b7b78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b7c24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r1 = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x256) = (uint8_t)r3;
    uint32_t r0 = 2;
    return ext_082b7b78(r0, r1, a2, r3);
}

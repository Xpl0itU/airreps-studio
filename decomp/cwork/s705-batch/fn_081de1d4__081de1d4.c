/*
 * fn_081de1d4 — S705 CM4 image, flash 0x081de1d4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   mov.w r2, #0x5800
 *   str r2, [r3]
 *   b.w ext_081de110
 *   .word 0xa2080000  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de110(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de1d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa2080000u;
    uint32_t r2 = 0x5800u;
    *(uint32_t *)(uintptr_t)r3 = r2;
    return ext_081de110(a0, a1, r2, r3);
}

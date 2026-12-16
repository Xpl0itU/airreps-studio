/*
 * fn_081de110 — S705 CM4 image, flash 0x081de110, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   ldr r3, [r2, #0x74]
 *   orr.w r3, r3, #1
 *   str r3, [r2, #0x74]
 *   b.w ext_081de09c
 *   .word 0xa2080000  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de09c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de110(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0xa2080000u;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x74);
    r3 = r3 | 1u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x74) = r3;
    return ext_081de09c(a0, a1, r2, r3);
}

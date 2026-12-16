/*
 * fn_081de834 — S705 CM4 image, flash 0x081DE834, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movw.w r2, #0x101
 *   str.w r2, [r3, #0x88]
 *   b.w ext_081de110
 *   .word 0xa2080000  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de110(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de834(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x101;
    *(uint32_t *)((uint8_t *)(uintptr_t)0xa2080000 + 0x88) = r2;
    return ext_081de110(a0, a1, r2, 0xa2080000);
}

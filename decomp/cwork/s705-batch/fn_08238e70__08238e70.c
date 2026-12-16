/*
 * fn_08238e70 — S705 CM4 image, flash 0x08238e70, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r3, #4
 *   strd.w r2, r3, [r1]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08238e70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(uintptr_t)a1 = 0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = 4u;
    return a0;
}

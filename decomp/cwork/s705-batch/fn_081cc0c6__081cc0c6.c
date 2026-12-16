/*
 * fn_081cc0c6 — S705 CM4 image, flash 0x081cc0c6, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #1
 *   strb.w r3, [r0, #0x51]
 *   strb.w r3, [r0, #0x50]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc0c6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 1;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x51) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x50) = (uint8_t)r3;
    return a0;
}

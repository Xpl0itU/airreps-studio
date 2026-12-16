/*
 * fn_0827ddac — S705 CM4 image, flash 0x0827ddac, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   lsrs r3, r1, #8
 *   strb r3, [r0, #1]
 *   strb r1, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827ddac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 >> 8;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = (uint8_t)r3;
    *(uint8_t *)(uintptr_t)a0 = (uint8_t)a1;
    return a0;
}

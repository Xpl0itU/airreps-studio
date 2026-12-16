/*
 * fn_0835caac — S705 CM4 image, flash 0x0835caac, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   lsrs r2, r1, #3
 *   movs r3, #1
 *   and.w r1, r1, #7
 *   lsls r3, r1
 *   ldrb r1, [r0, r2]
 *   bic.w r1, r1, r3
 *   strb r1, [r0, r2]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835caac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1 >> 3;
    uint32_t r3 = 1;
    uint32_t r1 = a1 & 7;
    r3 <<= r1;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2);
    r1 &= ~r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2) = r1;
    return a0;
}

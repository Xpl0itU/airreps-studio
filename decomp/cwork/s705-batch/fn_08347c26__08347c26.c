/*
 * fn_08347c26 — S705 CM4 image, flash 0x08347c26, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #2]
 *   ldrb r2, [r0, #1]
 *   lsrs r3, r3, #2
 *   and.w r2, r2, #7
 *   adds r3, #4
 *   add.w r0, r3, r2, lsl #6
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08347c26(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    r3 >>= 2;
    r2 &= 7;
    r3 += 4;
    return r3 + (r2 << 6);
}

/*
 * fn_082e2ddc — S705 CM4 image, flash 0x082e2ddc, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x10]
 *   ldr r0, [r2, #8]
 *   movw.w r3, #0x271
 *   muls r3, r0, r3
 *   ldrh r0, [r2, #0xc]
 *   add.w r0, r0, r3, lsr #1
 *   bx lr
 *   .word 0x142461b8  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2ddc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x142461b8;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 8);
    uint32_t r3 = 0x271;
    r3 *= r0;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r2 + 0xc);
    r0 += r3 >> 1;
    return r0;
}

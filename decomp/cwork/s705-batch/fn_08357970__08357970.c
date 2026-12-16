/*
 * fn_08357970 — S705 CM4 image, flash 0x08357970, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   ldr r2, [pc, #0x14]
 *   add r3, r0
 *   mov.w r1, #0x1b4
 *   ldrb.w r3, [r3, #-0x2]
 *   mla.w r3, r1, r3, r2
 *   str.w r0, [r3, #0x5f0]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08357970(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    uint32_t r2 = 0x04025b98u;
    r3 = r3 + a0;
    uint32_t r1 = 0x1b4;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 - 2);
    r3 = r1 * r3 + r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x5f0) = a0;
    return a0;
}

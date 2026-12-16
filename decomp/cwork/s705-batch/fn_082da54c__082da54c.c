/*
 * fn_082da54c — S705 CM4 image, flash 0x082da54c, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   ldr r2, [pc, #0x18]
 *   add r0, r3
 *   mov.w r1, #0x1b4
 *   ldrb.w r3, [r0, #-0x2]
 *   mla.w r3, r1, r3, r2
 *   ldrh r2, [r0, #2]
 *   lsls r2, r2, #1
 *   str.w r2, [r3, #0x618]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082da54c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1, r2, r3;

    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0);
    r2 = 0x04025b98u;
    r0 = r0 + r3;
    r1 = 0x1b4u;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 - 0x2);
    r3 = r1 * r3 + r2;
    r2 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 2);
    r2 = r2 << 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x618) = r2;
    return r0;
}

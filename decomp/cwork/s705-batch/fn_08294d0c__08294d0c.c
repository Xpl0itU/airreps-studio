/*
 * fn_08294d0c — S705 CM4 image, flash 0x08294d0c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x14]
 *   add.w r3, r0, r0, lsl #1
 *   ldr r0, [r2]
 *   add.w r0, r0, r3, lsl #4
 *   ldrb r3, [r0, #0xc]
 *   bfi.w r3, r1, #1, #1
 *   strb r3, [r0, #0xc]
 *   bx lr
 *   .word 0x14242768  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08294d0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14242768;
    uint32_t r3 = a0 + (a0 << 1);
    uint32_t r0 = *(uint32_t *)(uintptr_t)r2;
    r0 = r0 + (r3 << 4);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
    r3 = (r3 & ~0x2u) | ((a1 & 1u) << 1);
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xc) = (uint8_t)r3;
    return r0;
}

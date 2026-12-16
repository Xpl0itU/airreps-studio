/*
 * fn_082e0464 — S705 CM4 image, flash 0x082e0464, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   ldr r2, [pc, #0x18]
 *   add r3, r0
 *   mov.w r1, #0x24c
 *   ldrb r3, [r3, #4]
 *   mla.w r3, r1, r3, r2
 *   movs r2, #1
 *   str.w r0, [r3, #0xd88]
 *   strb.w r2, [r3, #0xd8c]
 *   bx lr
 *   .word 0x04026c30  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e0464(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1, r2, r3;

    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0);
    r2 = 0x04026c30u;
    r3 = r3 + r0;
    r1 = 0x24cu;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = r1 * r3 + r2;
    r2 = 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0xd88) = r0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xd8c) = r2;
    return r0;
}

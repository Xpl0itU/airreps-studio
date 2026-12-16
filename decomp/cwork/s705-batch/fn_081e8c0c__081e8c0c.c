/*
 * fn_081e8c0c — S705 CM4 image, flash 0x081e8c0c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3, #8]
 *   movs r4, #0x1c
 *   mla.w r0, r4, r0, r3
 *   movs r3, #0xc
 *   ldr r0, [r0, #0x14]
 *   muls r1, r3, r1
 *   ldrh r3, [r0, r1]
 *   subs r2, r3, r2
 *   strh r2, [r0, r1]
 *   pop {r4, pc}
 *   .word 0x142306f8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e8c0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x142306f8;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    uint32_t r4 = 0x1c;
    uint32_t r0 = r4 * a0 + r3;
    r3 = 0xc;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14);
    uint32_t r1 = r3 * a1;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + r1);
    uint32_t r2 = r3 - a2;
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + r1) = (uint16_t)r2;
    return r0;
}

/*
 * fn_0829172c — S705 CM4 image, flash 0x0829172c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   str r0, [sp]
 *   mov r4, r0
 *   ldrb r3, [r5, #0x10]
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #2
 *   bl ext_081fc2f0
 *   strb r4, [r5, #0x10]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x14241458  @ pool +0x1c
 *   .word 0x06030ee9  @ pool +0x20
 *   .word 0x083261e0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829172c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)0x14241458 + 0x10);
    uint32_t r0 = ext_081fc2f0(0x083261e0, 0x06030ee9, 2, r3);
    *(uint8_t *)((uint8_t *)(uintptr_t)0x14241458 + 0x10) = (uint8_t)a0;
    return r0;
}

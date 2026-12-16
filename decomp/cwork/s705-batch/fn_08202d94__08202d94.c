/*
 * fn_08202d94 — S705 CM4 image, flash 0x08202d94, 26 bytes.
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
 *   ldrb r3, [r5]
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #2
 *   bl ext_08302348
 *   strb r4, [r5]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x142323b5  @ pool +0x1c
 *   .word 0x06062701  @ pool +0x20
 *   .word 0x083309f8  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08202d94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp_slot = a0;
    uint32_t r5 = 0x142323b5;
    uint32_t r4 = a0;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r5;
    uint32_t r1 = 0x06062701;
    uint32_t r0 = 0x083309f8;
    uint32_t r2 = 2;
    uint32_t ret = ext_08302348(r0, r1, r2, r3);
    *(uint8_t *)(uintptr_t)r5 = (uint8_t)r4;
    (void)sp_slot;
    return ret;
}

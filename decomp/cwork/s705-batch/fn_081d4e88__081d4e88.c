/*
 * fn_081d4e88 — S705 CM4 image, flash 0x081d4e88, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_081cedb0
 *   ldr r3, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   strb r0, [r3]
 *   pop.w {r4, lr}
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0xc]
 *   b.w ext_08302348
 *   .word 0x1420a2b4  @ pool +0x1c
 *   .word 0x060086ed  @ pool +0x20
 *   .word 0x083310c0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cedb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d4e88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081cedb0(a0, a1, a2, a3);
    *(uint8_t *)(uintptr_t)0x1420a2b4 = (uint8_t)r0;
    uint32_t r3 = r0;
    return ext_08302348(0x083310c0, 0x060086ed, 1, r3);
}

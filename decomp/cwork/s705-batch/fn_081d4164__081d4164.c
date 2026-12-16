/*
 * fn_081d4164 — S705 CM4 image, flash 0x081d4164, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_08302348
 *   ldr r3, [pc, #0x14]
 *   movs r2, #1
 *   strb r2, [r3]
 *   pop.w {r3, lr}
 *   movs r0, #0
 *   b.w ext_081d40b0
 *   .word 0x083310c0  @ pool +0x1c
 *   .word 0x0600786d  @ pool +0x20
 *   .word 0x1420a280  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d40b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d4164(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x083310c0;
    uint32_t r1 = 0x0600786d;
    uint32_t r2 = 0;
    uint32_t r3 = a3;
    r0 = ext_08302348(r0, r1, r2, r3);
    r3 = 0x1420a280;
    r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r3 = a3;
    r0 = 0;
    return ext_081d40b0(r0, r1, r2, r3);
}

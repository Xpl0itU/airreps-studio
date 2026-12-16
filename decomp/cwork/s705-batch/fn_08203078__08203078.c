/*
 * fn_08203078 — S705 CM4 image, flash 0x08203078, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldrb r3, [r4]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   ldrb r0, [r4]
 *   pop {r4, pc}
 *   .word 0x142323c1  @ pool +0x14
 *   .word 0x06062abe  @ pool +0x18
 *   .word 0x083309f8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08203078(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142323c1;
    uint32_t r1 = 0x06062abe;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r4;
    uint32_t r0 = 0x083309f8;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    r0 = *(uint8_t *)(uintptr_t)r4;
    return r0;
}

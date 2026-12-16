/*
 * fn_08216700 — S705 CM4 image, flash 0x08216700, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   bl ext_08222080
 *   ldrh r3, [r4, #0x10]
 *   str r3, [sp]
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   mov r3, r4
 *   movs r2, #2
 *   bl ext_08302348
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x060797b3  @ pool +0x1c
 *   .word 0x0833122c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08222080(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08216700(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_08222080(a0, a1, a2, a3);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x10);
    uint32_t stack0 = r3;
    uint32_t r1 = 0x060797b3;
    uint32_t r0 = 0x0833122c;
    (void)stack0;
    r0 = ext_08302348(r0, r1, 2, r4);
    return r0;
}
